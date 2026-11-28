/* SPDX-License-Identifier: Apache-2.0
 * Copyright (c) 2026 The kido authors
 *
 * Clean-room BNNS BroadcastMatMul implementation for KidoDarwin's
 * Accelerate.framework, supporting Float32, Float16, and BFloat16 with
 * strict ARMv8.0-A ISA portability (pure integer bit conversions) and
 * multi-dimensional batch broadcasting backed by OpenBLAS cblas_sgemm.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define BNNS_MAX_TENSOR_DIMENSION 8

enum {
    BNNSDataTypeFloatBit = 0x10000u,
    BNNSDataTypeFloat16  = 0x10010u,
    BNNSDataTypeFloat32  = 0x10020u,
    BNNSDataTypeBFloat16 = 0x18010u,
};

enum {
    BNNSDataLayoutVector            = 0x10000u,
    BNNSDataLayout1DLastMajor       = 0x18000u,
    BNNSDataLayout1DFirstMajor      = 0x18001u,
    BNNSDataLayoutRowMajorMatrix    = 0x20000u,
    BNNSDataLayoutColumnMajorMatrix = 0x20001u,
    BNNSDataLayout2DLastMajor       = 0x28000u,
    BNNSDataLayout2DFirstMajor      = 0x28001u,
    BNNSDataLayout3DLastMajor       = 0x38000u,
    BNNSDataLayout3DFirstMajor      = 0x38001u,
    BNNSDataLayout4DLastMajor       = 0x48000u,
    BNNSDataLayout4DFirstMajor      = 0x48001u,
    BNNSDataLayout5DLastMajor       = 0x58000u,
    BNNSDataLayout5DFirstMajor      = 0x58001u,
    BNNSDataLayout6DLastMajor       = 0x68000u,
    BNNSDataLayout6DFirstMajor      = 0x68001u,
    BNNSDataLayout7DLastMajor       = 0x78000u,
    BNNSDataLayout7DFirstMajor      = 0x78001u,
    BNNSDataLayout8DLastMajor       = 0x88000u,
    BNNSDataLayout8DFirstMajor      = 0x88001u,
};

typedef uint32_t BNNSNDArrayFlags;
typedef uint32_t BNNSDataLayout;
typedef uint32_t BNNSDataType;
typedef void *BNNSFilter;
typedef int (*BNNSAlloc)(void **memptr, size_t alignment, size_t size);
typedef void (*BNNSFree)(void *ptr);

typedef struct {
    BNNSNDArrayFlags flags;
    BNNSDataLayout layout;
    size_t size[BNNS_MAX_TENSOR_DIMENSION];
    size_t stride[BNNS_MAX_TENSOR_DIMENSION];
    void *data;
    BNNSDataType data_type;
    void *table_data;
    BNNSDataType table_data_type;
    float data_scale;
    float data_bias;
} BNNSNDArrayDescriptor;

typedef struct {
    float alpha;
    float beta;
    bool transA;
    bool transB;
    bool quadratic;
    bool a_is_weights;
    bool b_is_weights;
    BNNSNDArrayDescriptor iA_desc;
    BNNSNDArrayDescriptor iB_desc;
    BNNSNDArrayDescriptor o_desc;
} BNNSLayerParametersBroadcastMatMul;

typedef struct {
    uint32_t flags;
    size_t n_threads;
    BNNSAlloc alloc_memory;
    BNNSFree free_memory;
} BNNSFilterParameters;

/* Exact ARM64 LP64 ABI layout assertions matching macOS Accelerate BNNS. */
_Static_assert(sizeof(BNNSNDArrayDescriptor) == 0xb0, "BNNSNDArrayDescriptor size mismatch");
_Static_assert(offsetof(BNNSNDArrayDescriptor, data_type) == 0x90, "data_type offset mismatch");
_Static_assert(offsetof(BNNSLayerParametersBroadcastMatMul, iA_desc) == 0x10, "iA_desc offset mismatch");
_Static_assert(offsetof(BNNSLayerParametersBroadcastMatMul, iB_desc) == 0xc0, "iB_desc offset mismatch");
_Static_assert(offsetof(BNNSLayerParametersBroadcastMatMul, o_desc) == 0x170, "o_desc offset mismatch");

enum CBLAS_ORDER { CblasRowMajor = 101, CblasColMajor = 102 };
enum CBLAS_TRANSPOSE { CblasNoTrans = 111, CblasTrans = 112 };

extern void cblas_sgemm(const enum CBLAS_ORDER Order,
                        const enum CBLAS_TRANSPOSE TransA,
                        const enum CBLAS_TRANSPOSE TransB,
                        const int M, const int N, const int K,
                        const float alpha, const float *A, const int lda,
                        const float *B, const int ldb,
                        const float beta, float *C, const int ldc);

/* -------------------------------------------------------------------------
 * Portable IEEE-754 Float16 and BFloat16 bit-manipulation conversions
 * (zero FEAT_FP16 / FEAT_BF16 instructions, strictly ARMv8.0-A compatible)
 * ------------------------------------------------------------------------- */

static inline float f16_to_f32(uint16_t h) {
    uint32_t sign = ((uint32_t)(h & 0x8000u)) << 16;
    uint32_t exp  = (h >> 10) & 0x1fu;
    uint32_t frac = h & 0x03ffu;
    uint32_t bits;

    if (exp == 0) {
        if (frac == 0) {
            bits = sign;
        } else {
            /* Subnormal half -> normal float32. */
            exp = 127 - 14;
            while ((frac & 0x0400u) == 0) {
                frac <<= 1;
                exp--;
            }
            frac &= 0x03ffu;
            bits = sign | (exp << 23) | (frac << 13);
        }
    } else if (exp == 31) {
        bits = sign | 0x7f800000u | (frac << 13);
        if (frac != 0) bits |= 0x00400000u; /* quiet NaN */
    } else {
        bits = sign | ((exp + (127 - 15)) << 23) | (frac << 13);
    }

    float out;
    memcpy(&out, &bits, sizeof(out));
    return out;
}

static inline uint16_t f32_to_f16(float f) {
    uint32_t bits;
    memcpy(&bits, &f, sizeof(bits));
    uint32_t sign = (bits >> 16) & 0x8000u;
    int32_t exp   = (int32_t)((bits >> 23) & 0xffu) - 127 + 15;
    uint32_t frac = bits & 0x007fffffu;

    if ((bits & 0x7f800000u) == 0x7f800000u) {
        /* Inf or NaN. */
        if (frac != 0) {
            return (uint16_t)(sign | 0x7e00u | (frac >> 13));
        }
        return (uint16_t)(sign | 0x7c00u);
    }
    if (exp <= 0) {
        if (exp < -10) return (uint16_t)sign;
        frac |= 0x00800000u;
        uint32_t shift = (uint32_t)(14 - exp);
        uint32_t half_lsb = (frac >> shift) & 1u;
        uint32_t round_bias = (1u << (shift - 1)) - 1u + half_lsb;
        return (uint16_t)(sign | ((frac + round_bias) >> shift));
    }
    if (exp >= 31) {
        return (uint16_t)(sign | 0x7c00u);
    }
    /* Round to nearest even. */
    uint32_t rounded = frac + 0x00000fffu + ((frac >> 13) & 1u);
    if (rounded & 0x00800000u) {
        rounded = 0;
        exp++;
        if (exp >= 31) return (uint16_t)(sign | 0x7c00u);
    }
    return (uint16_t)(sign | ((uint32_t)exp << 10) | (rounded >> 13));
}

static inline float bf16_to_f32(uint16_t b) {
    uint32_t bits = ((uint32_t)b) << 16;
    float out;
    memcpy(&out, &bits, sizeof(out));
    return out;
}

static inline uint16_t f32_to_bf16(float f) {
    uint32_t bits;
    memcpy(&bits, &f, sizeof(bits));
    if ((bits & 0x7fffffffu) > 0x7f800000u) {
        /* Quiet NaN. */
        return (uint16_t)((bits >> 16) | 0x0040u);
    }
    uint32_t rounding = 0x7fffu + ((bits >> 16) & 1u);
    return (uint16_t)((bits + rounding) >> 16);
}

static inline float load_elem(const void *base, size_t idx, BNNSDataType dt) {
    switch (dt) {
    case BNNSDataTypeFloat32:  return ((const float *)base)[idx];
    case BNNSDataTypeFloat16:  return f16_to_f32(((const uint16_t *)base)[idx]);
    case BNNSDataTypeBFloat16: return bf16_to_f32(((const uint16_t *)base)[idx]);
    default:                   return 0.0f;
    }
}

static inline void store_elem(void *base, size_t idx, float val, BNNSDataType dt) {
    switch (dt) {
    case BNNSDataTypeFloat32:  ((float *)base)[idx] = val; break;
    case BNNSDataTypeFloat16:  ((uint16_t *)base)[idx] = f32_to_f16(val); break;
    case BNNSDataTypeBFloat16: ((uint16_t *)base)[idx] = f32_to_bf16(val); break;
    default: break;
    }
}

static bool supported_dtype(BNNSDataType dt) {
    return dt == BNNSDataTypeFloat32 || dt == BNNSDataTypeFloat16 || dt == BNNSDataTypeBFloat16;
}

typedef struct {
    size_t rank;
    size_t dims[BNNS_MAX_TENSOR_DIMENSION];    /* logical dims [0..rank-1], last two are (rows, cols) */
    size_t strides[BNNS_MAX_TENSOR_DIMENSION]; /* element stride for each logical dim */
    BNNSDataType dtype;
} ParsedTensor;

static bool parse_tensor(const BNNSNDArrayDescriptor *d, ParsedTensor *out) {
    if (!d || !supported_dtype(d->data_type)) return false;
    memset(out, 0, sizeof(*out));
    out->dtype = d->data_type;

    uint32_t layout = d->layout;
    if (layout == BNNSDataLayoutRowMajorMatrix) {
        /* size[0] = cols, size[1] = rows; idx = col*stride[0] + row*stride[1]. */
        size_t s0 = d->stride[0] ? d->stride[0] : 1;
        size_t s1 = d->stride[1] ? d->stride[1] : (d->size[0] * s0);
        out->rank = 2;
        out->dims[0] = d->size[1]; /* rows */
        out->dims[1] = d->size[0]; /* cols */
        out->strides[0] = s1;
        out->strides[1] = s0;
        return true;
    }
    if (layout == BNNSDataLayoutColumnMajorMatrix) {
        /* size[0] = rows, size[1] = cols; idx = row*stride[0] + col*stride[1]. */
        size_t s0 = d->stride[0] ? d->stride[0] : 1;
        size_t s1 = d->stride[1] ? d->stride[1] : (d->size[0] * s0);
        out->rank = 2;
        out->dims[0] = d->size[0];
        out->dims[1] = d->size[1];
        out->strides[0] = s0;
        out->strides[1] = s1;
        return true;
    }

    size_t rank = (size_t)((layout >> 16) & 0xfu);
    uint32_t kind = layout & 0xffffu;
    if (rank < 2 || rank > BNNS_MAX_TENSOR_DIMENSION) return false;

    if (kind == 0x8000u) {
        /* LastMajor: idx = sum_{k=0}^{rank-1} i_k * stride[k], size[k] = dim k. */
        size_t st[BNNS_MAX_TENSOR_DIMENSION];
        st[0] = d->stride[0] ? d->stride[0] : 1;
        for (size_t k = 1; k < rank; ++k) {
            st[k] = d->stride[k] ? d->stride[k] : (d->size[k - 1] * st[k - 1]);
        }
        out->rank = rank;
        for (size_t k = 0; k < rank; ++k) {
            out->dims[k] = d->size[k];
            out->strides[k] = st[k];
        }
        return true;
    }
    if (kind == 0x8001u) {
        /* FirstMajor: idx = sum_{k=0}^{rank-1} i_{rank-1-k} * stride[k], size[k] = dim k. */
        size_t st[BNNS_MAX_TENSOR_DIMENSION];
        st[0] = d->stride[0] ? d->stride[0] : 1;
        for (size_t k = 1; k < rank; ++k) {
            st[k] = d->stride[k] ? d->stride[k] : (d->size[rank - k] * st[k - 1]);
        }
        out->rank = rank;
        for (size_t k = 0; k < rank; ++k) {
            out->dims[k] = d->size[k];
            out->strides[k] = st[rank - 1 - k];
        }
        return true;
    }

    return false;
}

typedef struct {
    float alpha;
    float beta;
    bool transA;
    bool transB;
    bool quadratic;
    size_t M;
    size_t N;
    size_t K;
    size_t n_batch_dims;
    size_t batch_dims[BNNS_MAX_TENSOR_DIMENSION];
    size_t batch_strides_A[BNNS_MAX_TENSOR_DIMENSION];
    size_t batch_strides_B[BNNS_MAX_TENSOR_DIMENSION];
    size_t batch_strides_O[BNNS_MAX_TENSOR_DIMENSION];
    size_t total_batches;
    /* 2D matrix strides in elements (logical row, col of the stored matrix). */
    size_t a_row_stride, a_col_stride;
    size_t b_row_stride, b_col_stride;
    size_t o_row_stride, o_col_stride;
    BNNSDataType dtA, dtB, dtO;
    BNNSFree free_fn;
} BroadcastMatMulFilter;

BNNSFilter BNNSFilterCreateLayerBroadcastMatMul(
    const BNNSLayerParametersBroadcastMatMul *layer_params,
    const BNNSFilterParameters *filter_params)
{
    if (!layer_params) return NULL;

    ParsedTensor ta, tb, to;
    if (!parse_tensor(&layer_params->iA_desc, &ta)) return NULL;
    if (layer_params->quadratic) {
        tb = ta;
    } else {
        if (!parse_tensor(&layer_params->iB_desc, &tb)) return NULL;
    }
    if (!parse_tensor(&layer_params->o_desc, &to)) return NULL;

    size_t a_rows = ta.dims[ta.rank - 2];
    size_t a_cols = ta.dims[ta.rank - 1];
    size_t b_rows = tb.dims[tb.rank - 2];
    size_t b_cols = tb.dims[tb.rank - 1];
    size_t o_rows = to.dims[to.rank - 2];
    size_t o_cols = to.dims[to.rank - 1];

    size_t M = layer_params->transA ? a_cols : a_rows;
    size_t K_a = layer_params->transA ? a_rows : a_cols;
    size_t K_b = layer_params->transB ? b_cols : b_rows;
    size_t N = layer_params->transB ? b_rows : b_cols;

    if (K_a != K_b || M != o_rows || N != o_cols) return NULL;

    size_t nb_a = ta.rank - 2;
    size_t nb_b = tb.rank - 2;
    size_t nb_o = to.rank - 2;
    if (nb_o < nb_a || nb_o < nb_b) return NULL;

    BroadcastMatMulFilter *f = NULL;
    if (filter_params && filter_params->alloc_memory) {
        void *mem = NULL;
        if (filter_params->alloc_memory(&mem, 16, sizeof(*f)) != 0 || !mem) return NULL;
        f = (BroadcastMatMulFilter *)mem;
    } else {
        f = (BroadcastMatMulFilter *)malloc(sizeof(*f));
        if (!f) return NULL;
    }
    memset(f, 0, sizeof(*f));
    f->free_fn = (filter_params && filter_params->free_memory) ? filter_params->free_memory : NULL;

    f->alpha = layer_params->alpha;
    f->beta = layer_params->beta;
    f->transA = layer_params->transA;
    f->transB = layer_params->transB;
    f->quadratic = layer_params->quadratic;
    f->M = M;
    f->N = N;
    f->K = K_a;
    f->a_row_stride = ta.strides[ta.rank - 2];
    f->a_col_stride = ta.strides[ta.rank - 1];
    f->b_row_stride = tb.strides[tb.rank - 2];
    f->b_col_stride = tb.strides[tb.rank - 1];
    f->o_row_stride = to.strides[to.rank - 2];
    f->o_col_stride = to.strides[to.rank - 1];
    f->dtA = ta.dtype;
    f->dtB = tb.dtype;
    f->dtO = to.dtype;

    f->n_batch_dims = nb_o;
    size_t total = 1;
    for (size_t d = 0; d < nb_o; ++d) {
        size_t odim = to.dims[d];
        size_t adim = (d + nb_a >= nb_o) ? ta.dims[d + nb_a - nb_o] : 1;
        size_t bdim = (d + nb_b >= nb_o) ? tb.dims[d + nb_b - nb_o] : 1;
        size_t ast  = (d + nb_a >= nb_o) ? ta.strides[d + nb_a - nb_o] : 0;
        size_t bst  = (d + nb_b >= nb_o) ? tb.strides[d + nb_b - nb_o] : 0;

        if ((adim != 1 && adim != odim) || (bdim != 1 && bdim != odim)) {
            if (f->free_fn) f->free_fn(f);
            else free(f);
            return NULL;
        }
        f->batch_dims[d] = odim;
        f->batch_strides_O[d] = to.strides[d];
        f->batch_strides_A[d] = (adim == 1) ? 0 : ast;
        f->batch_strides_B[d] = (bdim == 1) ? 0 : bst;
        total *= odim;
    }
    f->total_batches = total;

    return (BNNSFilter)f;
}

static size_t dtype_elem_size(BNNSDataType dt) {
    return (dt == BNNSDataTypeFloat32) ? sizeof(float) : sizeof(uint16_t);
}

int BNNSFilterApplyTwoInput(BNNSFilter filter, const void *inA, const void *inB, void *out) {
    if (!filter || !inA || !out) return -1;
    const BroadcastMatMulFilter *f = (const BroadcastMatMulFilter *)filter;
    if (!f->quadratic && !inB) return -1;
    const void *ptrB_base = f->quadratic ? inA : inB;

    const size_t M = f->M;
    const size_t N = f->N;
    const size_t K = f->K;
    if (M == 0 || N == 0 || f->total_batches == 0) return 0;

    const size_t esA = dtype_elem_size(f->dtA);
    const size_t esB = dtype_elem_size(f->dtB);
    const size_t esO = dtype_elem_size(f->dtO);

    /* Direct zero-copy fast path for contiguous Float32 slices. */
    const bool a_rm = (f->a_col_stride == 1 && f->a_row_stride >= (f->transA ? M : K));
    const bool a_cm = (f->a_row_stride == 1 && f->a_col_stride >= (f->transA ? K : M));
    const bool b_rm = (f->b_col_stride == 1 && f->b_row_stride >= (f->transB ? K : N));
    const bool b_cm = (f->b_row_stride == 1 && f->b_col_stride >= (f->transB ? N : K));
    const bool o_rm = (f->o_col_stride == 1 && f->o_row_stride >= N);
    const bool f32_fast = (f->dtA == BNNSDataTypeFloat32 &&
                           f->dtB == BNNSDataTypeFloat32 &&
                           f->dtO == BNNSDataTypeFloat32 &&
                           (a_rm || a_cm) && (b_rm || b_cm) && o_rm &&
                           M <= 0x7fffffffu && N <= 0x7fffffffu && K <= 0x7fffffffu);

    float stack_a[1024], stack_b[1024], stack_c[1024];
    float *a_buf = NULL, *b_buf = NULL, *c_buf = NULL;
    bool free_a = false, free_b = false, free_c = false;

    if (!f32_fast && K > 0) {
        size_t sz_a = M * K;
        size_t sz_b = K * N;
        size_t sz_c = M * N;
        if (sz_a <= 1024) {
            a_buf = stack_a;
        } else {
            a_buf = (float *)malloc(sz_a * sizeof(float));
            free_a = true;
        }
        if (sz_b <= 1024) {
            b_buf = stack_b;
        } else {
            b_buf = (float *)malloc(sz_b * sizeof(float));
            free_b = true;
        }
        if (sz_c <= 1024) {
            c_buf = stack_c;
        } else {
            c_buf = (float *)malloc(sz_c * sizeof(float));
            free_c = true;
        }
        if (!a_buf || !b_buf || !c_buf) {
            if (free_a) free(a_buf);
            if (free_b) free(b_buf);
            if (free_c) free(c_buf);
            return -1;
        }
    }

    for (size_t batch = 0; batch < f->total_batches; ++batch) {
        size_t rem = batch;
        size_t offA = 0, offB = 0, offO = 0;
        for (size_t d = f->n_batch_dims; d > 0; --d) {
            size_t idx = d - 1;
            size_t coord = rem % f->batch_dims[idx];
            rem /= f->batch_dims[idx];
            offA += coord * f->batch_strides_A[idx];
            offB += coord * f->batch_strides_B[idx];
            offO += coord * f->batch_strides_O[idx];
        }

        const char *pA = (const char *)inA + offA * esA;
        const char *pB = (const char *)ptrB_base + offB * esB;
        char *pO = (char *)out + offO * esO;

        if (K == 0) {
            for (size_t r = 0; r < M; ++r) {
                for (size_t c = 0; c < N; ++c) {
                    size_t oi = r * f->o_row_stride + c * f->o_col_stride;
                    float v = (f->beta != 0.0f) ? (f->beta * load_elem(pO, oi, f->dtO)) : 0.0f;
                    store_elem(pO, oi, v, f->dtO);
                }
            }
            continue;
        }

        if (f32_fast) {
            enum CBLAS_TRANSPOSE opA = (a_rm ? (f->transA ? CblasTrans : CblasNoTrans)
                                             : (f->transA ? CblasNoTrans : CblasTrans));
            int lda = (int)(a_rm ? f->a_row_stride : f->a_col_stride);
            enum CBLAS_TRANSPOSE opB = (b_rm ? (f->transB ? CblasTrans : CblasNoTrans)
                                             : (f->transB ? CblasNoTrans : CblasTrans));
            int ldb = (int)(b_rm ? f->b_row_stride : f->b_col_stride);
            int ldc = (int)f->o_row_stride;
            cblas_sgemm(CblasRowMajor, opA, opB, (int)M, (int)N, (int)K,
                        f->alpha, (const float *)pA, lda,
                        (const float *)pB, ldb,
                        f->beta, (float *)pO, ldc);
            continue;
        }

        /* Gather op(A) [M x K] row-major into float32 buffer. */
        if (!f->transA) {
            for (size_t i = 0; i < M; ++i) {
                size_t row_off = i * f->a_row_stride;
                float *dst = a_buf + i * K;
                for (size_t k = 0; k < K; ++k) {
                    dst[k] = load_elem(pA, row_off + k * f->a_col_stride, f->dtA);
                }
            }
        } else {
            for (size_t i = 0; i < M; ++i) {
                size_t col_off = i * f->a_col_stride;
                float *dst = a_buf + i * K;
                for (size_t k = 0; k < K; ++k) {
                    dst[k] = load_elem(pA, k * f->a_row_stride + col_off, f->dtA);
                }
            }
        }

        /* Gather op(B) [K x N] row-major into float32 buffer. */
        if (!f->transB) {
            for (size_t k = 0; k < K; ++k) {
                size_t row_off = k * f->b_row_stride;
                float *dst = b_buf + k * N;
                for (size_t j = 0; j < N; ++j) {
                    dst[j] = load_elem(pB, row_off + j * f->b_col_stride, f->dtB);
                }
            }
        } else {
            for (size_t k = 0; k < K; ++k) {
                size_t col_off = k * f->b_col_stride;
                float *dst = b_buf + k * N;
                for (size_t j = 0; j < N; ++j) {
                    dst[j] = load_elem(pB, j * f->b_row_stride + col_off, f->dtB);
                }
            }
        }

        /* Load existing output into c_buf when beta != 0. */
        if (f->beta != 0.0f) {
            for (size_t i = 0; i < M; ++i) {
                size_t row_off = i * f->o_row_stride;
                float *dst = c_buf + i * N;
                for (size_t j = 0; j < N; ++j) {
                    dst[j] = load_elem(pO, row_off + j * f->o_col_stride, f->dtO);
                }
            }
        }

        cblas_sgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans,
                    (int)M, (int)N, (int)K,
                    f->alpha, a_buf, (int)K,
                    b_buf, (int)N,
                    f->beta, c_buf, (int)N);

        /* Scatter float32 result into destination tensor type/layout. */
        for (size_t i = 0; i < M; ++i) {
            size_t row_off = i * f->o_row_stride;
            const float *src = c_buf + i * N;
            for (size_t j = 0; j < N; ++j) {
                store_elem(pO, row_off + j * f->o_col_stride, src[j], f->dtO);
            }
        }
    }

    if (free_a) free(a_buf);
    if (free_b) free(b_buf);
    if (free_c) free(c_buf);
    return 0;
}

void BNNSFilterDestroy(BNNSFilter filter) {
    if (!filter) return;
    BroadcastMatMulFilter *f = (BroadcastMatMulFilter *)filter;
    BNNSFree fn = f->free_fn;
    if (fn) fn(f);
    else free(f);
}

/* SPDX-License-Identifier: Apache-2.0
 * Copyright (c) 2026 The kido authors
 *
 * Clean-room core vDSP vector, matrix, and radix-2 FFT routines for
 * KidoDarwin's Accelerate.framework (single and double precision).
 */

#include <limits.h>
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

typedef unsigned long vDSP_Length;
typedef long long vDSP_Stride;
typedef int FFTDirection;
typedef int FFTRadix;

typedef struct DSPSplitComplex {
    float *realp;
    float *imagp;
} DSPSplitComplex;

typedef struct DSPDoubleSplitComplex {
    double *realp;
    double *imagp;
} DSPDoubleSplitComplex;

enum CBLAS_ORDER { CblasRowMajor = 101, CblasColMajor = 102 };
enum CBLAS_TRANSPOSE { CblasNoTrans = 111, CblasTrans = 112 };

extern void cblas_sgemm(const enum CBLAS_ORDER Order,
                        const enum CBLAS_TRANSPOSE TransA,
                        const enum CBLAS_TRANSPOSE TransB,
                        const int M, const int N, const int K,
                        const float alpha, const float *A, const int lda,
                        const float *B, const int ldb,
                        const float beta, float *C, const int ldc);

extern void cblas_dgemm(const enum CBLAS_ORDER Order,
                        const enum CBLAS_TRANSPOSE TransA,
                        const enum CBLAS_TRANSPOSE TransB,
                        const int M, const int N, const int K,
                        const double alpha, const double *A, const int lda,
                        const double *B, const int ldb,
                        const double beta, double *C, const int ldc);

/* =========================================================================
 * Single-precision vector & matrix operations
 * ========================================================================= */

void vDSP_vadd(const float *A, vDSP_Stride IA,
               const float *B, vDSP_Stride IB,
               float *C, vDSP_Stride IC, vDSP_Length N) {
    if (IA == 1 && IB == 1 && IC == 1) {
        for (vDSP_Length i = 0; i < N; ++i) C[i] = A[i] + B[i];
    } else {
        for (vDSP_Length i = 0; i < N; ++i) C[i * IC] = A[i * IA] + B[i * IB];
    }
}

/* Note Apple vDSP argument order: first vector is B, second is A; computes A - B. */
void vDSP_vsub(const float *B, vDSP_Stride IB,
               const float *A, vDSP_Stride IA,
               float *C, vDSP_Stride IC, vDSP_Length N) {
    if (IA == 1 && IB == 1 && IC == 1) {
        for (vDSP_Length i = 0; i < N; ++i) C[i] = A[i] - B[i];
    } else {
        for (vDSP_Length i = 0; i < N; ++i) C[i * IC] = A[i * IA] - B[i * IB];
    }
}

void vDSP_vmul(const float *A, vDSP_Stride IA,
               const float *B, vDSP_Stride IB,
               float *C, vDSP_Stride IC, vDSP_Length N) {
    if (IA == 1 && IB == 1 && IC == 1) {
        for (vDSP_Length i = 0; i < N; ++i) C[i] = A[i] * B[i];
    } else {
        for (vDSP_Length i = 0; i < N; ++i) C[i * IC] = A[i * IA] * B[i * IB];
    }
}

/* Note Apple vDSP argument order: first vector is B, second is A; computes A / B. */
void vDSP_vdiv(const float *B, vDSP_Stride IB,
               const float *A, vDSP_Stride IA,
               float *C, vDSP_Stride IC, vDSP_Length N) {
    if (IA == 1 && IB == 1 && IC == 1) {
        for (vDSP_Length i = 0; i < N; ++i) C[i] = A[i] / B[i];
    } else {
        for (vDSP_Length i = 0; i < N; ++i) C[i * IC] = A[i * IA] / B[i * IB];
    }
}

void vDSP_vma(const float *A, vDSP_Stride IA,
              const float *B, vDSP_Stride IB,
              const float *C, vDSP_Stride IC,
              float *D, vDSP_Stride ID, vDSP_Length N) {
    if (IA == 1 && IB == 1 && IC == 1 && ID == 1) {
        for (vDSP_Length i = 0; i < N; ++i) D[i] = A[i] * B[i] + C[i];
    } else {
        for (vDSP_Length i = 0; i < N; ++i) D[i * ID] = A[i * IA] * B[i * IB] + C[i * IC];
    }
}

void vDSP_vsma(const float *A, vDSP_Stride IA,
               const float *B,
               const float *C, vDSP_Stride IC,
               float *D, vDSP_Stride ID, vDSP_Length N) {
    const float s = *B;
    if (IA == 1 && IC == 1 && ID == 1) {
        for (vDSP_Length i = 0; i < N; ++i) D[i] = A[i] * s + C[i];
    } else {
        for (vDSP_Length i = 0; i < N; ++i) D[i * ID] = A[i * IA] * s + C[i * IC];
    }
}

void vDSP_vsadd(const float *A, vDSP_Stride IA,
                const float *B,
                float *C, vDSP_Stride IC, vDSP_Length N) {
    const float s = *B;
    if (IA == 1 && IC == 1) {
        for (vDSP_Length i = 0; i < N; ++i) C[i] = A[i] + s;
    } else {
        for (vDSP_Length i = 0; i < N; ++i) C[i * IC] = A[i * IA] + s;
    }
}

void vDSP_vsmul(const float *A, vDSP_Stride IA,
                const float *B,
                float *C, vDSP_Stride IC, vDSP_Length N) {
    const float s = *B;
    if (IA == 1 && IC == 1) {
        for (vDSP_Length i = 0; i < N; ++i) C[i] = A[i] * s;
    } else {
        for (vDSP_Length i = 0; i < N; ++i) C[i * IC] = A[i * IA] * s;
    }
}

void vDSP_dotpr(const float *A, vDSP_Stride IA,
                const float *B, vDSP_Stride IB,
                float *C, vDSP_Length N) {
    double sum = 0.0;
    if (IA == 1 && IB == 1) {
        for (vDSP_Length i = 0; i < N; ++i) sum += (double)A[i] * (double)B[i];
    } else {
        for (vDSP_Length i = 0; i < N; ++i) sum += (double)A[i * IA] * (double)B[i * IB];
    }
    *C = (float)sum;
}

void vDSP_svesq(const float *A, vDSP_Stride IA, float *C, vDSP_Length N) {
    double sum = 0.0;
    if (IA == 1) {
        for (vDSP_Length i = 0; i < N; ++i) {
            double v = (double)A[i];
            sum += v * v;
        }
    } else {
        for (vDSP_Length i = 0; i < N; ++i) {
            double v = (double)A[i * IA];
            sum += v * v;
        }
    }
    *C = (float)sum;
}

void vDSP_sve(const float *A, vDSP_Stride IA, float *C, vDSP_Length N) {
    double sum = 0.0;
    if (IA == 1) {
        for (vDSP_Length i = 0; i < N; ++i) sum += (double)A[i];
    } else {
        for (vDSP_Length i = 0; i < N; ++i) sum += (double)A[i * IA];
    }
    *C = (float)sum;
}

void vDSP_meanv(const float *A, vDSP_Stride IA, float *C, vDSP_Length N) {
    if (N == 0) {
        *C = 0.0f;
        return;
    }
    double sum = 0.0;
    if (IA == 1) {
        for (vDSP_Length i = 0; i < N; ++i) sum += (double)A[i];
    } else {
        for (vDSP_Length i = 0; i < N; ++i) sum += (double)A[i * IA];
    }
    *C = (float)(sum / (double)N);
}

void vDSP_maxv(const float *A, vDSP_Stride IA, float *C, vDSP_Length N) {
    if (N == 0) {
        *C = -INFINITY;
        return;
    }
    float best = A[0];
    for (vDSP_Length i = 1; i < N; ++i) {
        float v = A[i * IA];
        if (v > best) best = v;
    }
    *C = best;
}

void vDSP_minv(const float *A, vDSP_Stride IA, float *C, vDSP_Length N) {
    if (N == 0) {
        *C = INFINITY;
        return;
    }
    float best = A[0];
    for (vDSP_Length i = 1; i < N; ++i) {
        float v = A[i * IA];
        if (v < best) best = v;
    }
    *C = best;
}

void vDSP_vclip(const float *A, vDSP_Stride IA,
                const float *B, const float *C,
                float *D, vDSP_Stride ID, vDSP_Length N) {
    const float lo = *B;
    const float hi = *C;
    if (IA == 1 && ID == 1) {
        for (vDSP_Length i = 0; i < N; ++i) {
            float v = A[i];
            D[i] = (v < lo) ? lo : ((v > hi) ? hi : v);
        }
    } else {
        for (vDSP_Length i = 0; i < N; ++i) {
            float v = A[i * IA];
            D[i * ID] = (v < lo) ? lo : ((v > hi) ? hi : v);
        }
    }
}

void vDSP_vabs(const float *A, vDSP_Stride IA, float *C, vDSP_Stride IC, vDSP_Length N) {
    if (IA == 1 && IC == 1) {
        for (vDSP_Length i = 0; i < N; ++i) C[i] = fabsf(A[i]);
    } else {
        for (vDSP_Length i = 0; i < N; ++i) C[i * IC] = fabsf(A[i * IA]);
    }
}

void vDSP_vneg(const float *A, vDSP_Stride IA, float *C, vDSP_Stride IC, vDSP_Length N) {
    if (IA == 1 && IC == 1) {
        for (vDSP_Length i = 0; i < N; ++i) C[i] = -A[i];
    } else {
        for (vDSP_Length i = 0; i < N; ++i) C[i * IC] = -A[i * IA];
    }
}

void vDSP_vclr(float *C, vDSP_Stride IC, vDSP_Length N) {
    if (IC == 1) {
        for (vDSP_Length i = 0; i < N; ++i) C[i] = 0.0f;
    } else {
        for (vDSP_Length i = 0; i < N; ++i) C[i * IC] = 0.0f;
    }
}

void vDSP_vfill(const float *A, float *C, vDSP_Stride IC, vDSP_Length N) {
    const float v = *A;
    if (IC == 1) {
        for (vDSP_Length i = 0; i < N; ++i) C[i] = v;
    } else {
        for (vDSP_Length i = 0; i < N; ++i) C[i * IC] = v;
    }
}

void vDSP_mmul(const float *A, vDSP_Stride IA,
               const float *B, vDSP_Stride IB,
               float *C, vDSP_Stride IC,
               vDSP_Length M, vDSP_Length N, vDSP_Length P) {
    if (M == 0 || N == 0) return;
    if (P == 0) {
        vDSP_vclr(C, IC, M * N);
        return;
    }
    if (IA == 1 && IB == 1 && IC == 1 &&
        M <= (vDSP_Length)INT_MAX && N <= (vDSP_Length)INT_MAX && P <= (vDSP_Length)INT_MAX) {
        cblas_sgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans,
                    (int)M, (int)N, (int)P, 1.0f, A, (int)P, B, (int)N, 0.0f, C, (int)N);
        return;
    }
    for (vDSP_Length m = 0; m < M; ++m) {
        for (vDSP_Length n = 0; n < N; ++n) {
            double acc = 0.0;
            for (vDSP_Length p = 0; p < P; ++p) {
                acc += (double)A[(m * P + p) * IA] * (double)B[(p * N + n) * IB];
            }
            C[(m * N + n) * IC] = (float)acc;
        }
    }
}

/* A has shape [N][M] (stride IA); C has shape [M][N] (stride IC). */
void vDSP_mtrans(const float *A, vDSP_Stride IA,
                 float *C, vDSP_Stride IC,
                 vDSP_Length M, vDSP_Length N) {
    for (vDSP_Length m = 0; m < M; ++m) {
        for (vDSP_Length n = 0; n < N; ++n) {
            C[(m * N + n) * IC] = A[(n * M + m) * IA];
        }
    }
}

/* =========================================================================
 * Double-precision vector & matrix operations
 * ========================================================================= */

void vDSP_vaddD(const double *A, vDSP_Stride IA,
                const double *B, vDSP_Stride IB,
                double *C, vDSP_Stride IC, vDSP_Length N) {
    if (IA == 1 && IB == 1 && IC == 1) {
        for (vDSP_Length i = 0; i < N; ++i) C[i] = A[i] + B[i];
    } else {
        for (vDSP_Length i = 0; i < N; ++i) C[i * IC] = A[i * IA] + B[i * IB];
    }
}

void vDSP_vsubD(const double *B, vDSP_Stride IB,
                const double *A, vDSP_Stride IA,
                double *C, vDSP_Stride IC, vDSP_Length N) {
    if (IA == 1 && IB == 1 && IC == 1) {
        for (vDSP_Length i = 0; i < N; ++i) C[i] = A[i] - B[i];
    } else {
        for (vDSP_Length i = 0; i < N; ++i) C[i * IC] = A[i * IA] - B[i * IB];
    }
}

void vDSP_vmulD(const double *A, vDSP_Stride IA,
                const double *B, vDSP_Stride IB,
                double *C, vDSP_Stride IC, vDSP_Length N) {
    if (IA == 1 && IB == 1 && IC == 1) {
        for (vDSP_Length i = 0; i < N; ++i) C[i] = A[i] * B[i];
    } else {
        for (vDSP_Length i = 0; i < N; ++i) C[i * IC] = A[i * IA] * B[i * IB];
    }
}

void vDSP_vdivD(const double *B, vDSP_Stride IB,
                const double *A, vDSP_Stride IA,
                double *C, vDSP_Stride IC, vDSP_Length N) {
    if (IA == 1 && IB == 1 && IC == 1) {
        for (vDSP_Length i = 0; i < N; ++i) C[i] = A[i] / B[i];
    } else {
        for (vDSP_Length i = 0; i < N; ++i) C[i * IC] = A[i * IA] / B[i * IB];
    }
}

void vDSP_vmaD(const double *A, vDSP_Stride IA,
               const double *B, vDSP_Stride IB,
               const double *C, vDSP_Stride IC,
               double *D, vDSP_Stride ID, vDSP_Length N) {
    if (IA == 1 && IB == 1 && IC == 1 && ID == 1) {
        for (vDSP_Length i = 0; i < N; ++i) D[i] = A[i] * B[i] + C[i];
    } else {
        for (vDSP_Length i = 0; i < N; ++i) D[i * ID] = A[i * IA] * B[i * IB] + C[i * IC];
    }
}

void vDSP_vsmaD(const double *A, vDSP_Stride IA,
                const double *B,
                const double *C, vDSP_Stride IC,
                double *D, vDSP_Stride ID, vDSP_Length N) {
    const double s = *B;
    if (IA == 1 && IC == 1 && ID == 1) {
        for (vDSP_Length i = 0; i < N; ++i) D[i] = A[i] * s + C[i];
    } else {
        for (vDSP_Length i = 0; i < N; ++i) D[i * ID] = A[i * IA] * s + C[i * IC];
    }
}

void vDSP_vsaddD(const double *A, vDSP_Stride IA,
                 const double *B,
                 double *C, vDSP_Stride IC, vDSP_Length N) {
    const double s = *B;
    if (IA == 1 && IC == 1) {
        for (vDSP_Length i = 0; i < N; ++i) C[i] = A[i] + s;
    } else {
        for (vDSP_Length i = 0; i < N; ++i) C[i * IC] = A[i * IA] + s;
    }
}

void vDSP_vsmulD(const double *A, vDSP_Stride IA,
                 const double *B,
                 double *C, vDSP_Stride IC, vDSP_Length N) {
    const double s = *B;
    if (IA == 1 && IC == 1) {
        for (vDSP_Length i = 0; i < N; ++i) C[i] = A[i] * s;
    } else {
        for (vDSP_Length i = 0; i < N; ++i) C[i * IC] = A[i * IA] * s;
    }
}

void vDSP_dotprD(const double *A, vDSP_Stride IA,
                 const double *B, vDSP_Stride IB,
                 double *C, vDSP_Length N) {
    double sum = 0.0;
    if (IA == 1 && IB == 1) {
        for (vDSP_Length i = 0; i < N; ++i) sum += A[i] * B[i];
    } else {
        for (vDSP_Length i = 0; i < N; ++i) sum += A[i * IA] * B[i * IB];
    }
    *C = sum;
}

void vDSP_svesqD(const double *A, vDSP_Stride IA, double *C, vDSP_Length N) {
    double sum = 0.0;
    if (IA == 1) {
        for (vDSP_Length i = 0; i < N; ++i) sum += A[i] * A[i];
    } else {
        for (vDSP_Length i = 0; i < N; ++i) {
            double v = A[i * IA];
            sum += v * v;
        }
    }
    *C = sum;
}

void vDSP_sveD(const double *A, vDSP_Stride IA, double *C, vDSP_Length N) {
    double sum = 0.0;
    if (IA == 1) {
        for (vDSP_Length i = 0; i < N; ++i) sum += A[i];
    } else {
        for (vDSP_Length i = 0; i < N; ++i) sum += A[i * IA];
    }
    *C = sum;
}

void vDSP_meanvD(const double *A, vDSP_Stride IA, double *C, vDSP_Length N) {
    if (N == 0) {
        *C = 0.0;
        return;
    }
    double sum = 0.0;
    if (IA == 1) {
        for (vDSP_Length i = 0; i < N; ++i) sum += A[i];
    } else {
        for (vDSP_Length i = 0; i < N; ++i) sum += A[i * IA];
    }
    *C = sum / (double)N;
}

void vDSP_maxvD(const double *A, vDSP_Stride IA, double *C, vDSP_Length N) {
    if (N == 0) {
        *C = -INFINITY;
        return;
    }
    double best = A[0];
    for (vDSP_Length i = 1; i < N; ++i) {
        double v = A[i * IA];
        if (v > best) best = v;
    }
    *C = best;
}

void vDSP_minvD(const double *A, vDSP_Stride IA, double *C, vDSP_Length N) {
    if (N == 0) {
        *C = INFINITY;
        return;
    }
    double best = A[0];
    for (vDSP_Length i = 1; i < N; ++i) {
        double v = A[i * IA];
        if (v < best) best = v;
    }
    *C = best;
}

void vDSP_vclipD(const double *A, vDSP_Stride IA,
                 const double *B, const double *C,
                 double *D, vDSP_Stride ID, vDSP_Length N) {
    const double lo = *B;
    const double hi = *C;
    if (IA == 1 && ID == 1) {
        for (vDSP_Length i = 0; i < N; ++i) {
            double v = A[i];
            D[i] = (v < lo) ? lo : ((v > hi) ? hi : v);
        }
    } else {
        for (vDSP_Length i = 0; i < N; ++i) {
            double v = A[i * IA];
            D[i * ID] = (v < lo) ? lo : ((v > hi) ? hi : v);
        }
    }
}

void vDSP_vabsD(const double *A, vDSP_Stride IA, double *C, vDSP_Stride IC, vDSP_Length N) {
    if (IA == 1 && IC == 1) {
        for (vDSP_Length i = 0; i < N; ++i) C[i] = fabs(A[i]);
    } else {
        for (vDSP_Length i = 0; i < N; ++i) C[i * IC] = fabs(A[i * IA]);
    }
}

void vDSP_vnegD(const double *A, vDSP_Stride IA, double *C, vDSP_Stride IC, vDSP_Length N) {
    if (IA == 1 && IC == 1) {
        for (vDSP_Length i = 0; i < N; ++i) C[i] = -A[i];
    } else {
        for (vDSP_Length i = 0; i < N; ++i) C[i * IC] = -A[i * IA];
    }
}

void vDSP_vclrD(double *C, vDSP_Stride IC, vDSP_Length N) {
    if (IC == 1) {
        for (vDSP_Length i = 0; i < N; ++i) C[i] = 0.0;
    } else {
        for (vDSP_Length i = 0; i < N; ++i) C[i * IC] = 0.0;
    }
}

void vDSP_vfillD(const double *A, double *C, vDSP_Stride IC, vDSP_Length N) {
    const double v = *A;
    if (IC == 1) {
        for (vDSP_Length i = 0; i < N; ++i) C[i] = v;
    } else {
        for (vDSP_Length i = 0; i < N; ++i) C[i * IC] = v;
    }
}

void vDSP_mmulD(const double *A, vDSP_Stride IA,
                const double *B, vDSP_Stride IB,
                double *C, vDSP_Stride IC,
                vDSP_Length M, vDSP_Length N, vDSP_Length P) {
    if (M == 0 || N == 0) return;
    if (P == 0) {
        vDSP_vclrD(C, IC, M * N);
        return;
    }
    if (IA == 1 && IB == 1 && IC == 1 &&
        M <= (vDSP_Length)INT_MAX && N <= (vDSP_Length)INT_MAX && P <= (vDSP_Length)INT_MAX) {
        cblas_dgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans,
                    (int)M, (int)N, (int)P, 1.0, A, (int)P, B, (int)N, 0.0, C, (int)N);
        return;
    }
    for (vDSP_Length m = 0; m < M; ++m) {
        for (vDSP_Length n = 0; n < N; ++n) {
            double acc = 0.0;
            for (vDSP_Length p = 0; p < P; ++p) {
                acc += A[(m * P + p) * IA] * B[(p * N + n) * IB];
            }
            C[(m * N + n) * IC] = acc;
        }
    }
}

void vDSP_mtransD(const double *A, vDSP_Stride IA,
                  double *C, vDSP_Stride IC,
                  vDSP_Length M, vDSP_Length N) {
    for (vDSP_Length m = 0; m < M; ++m) {
        for (vDSP_Length n = 0; n < N; ++n) {
            C[(m * N + n) * IC] = A[(n * M + m) * IA];
        }
    }
}

/* =========================================================================
 * Radix-2 Complex & Real In-Place FFT (single and double precision)
 * Matches Apple Accelerate vDSP scaling:
 *   vDSP_fft_zip:  Forward scale = 1, Inverse scale = 1 (round-trip = N)
 *   vDSP_fft_zrip: Forward scale = 2, Inverse scale = 1 (round-trip = 2*N)
 * ========================================================================= */

#define KIDO_TWO_PI 6.283185307179586476925286766559005768

struct OpaqueFFTSetup {
    vDSP_Length max_log2n;
    double *cos_tbl; /* length max_n / 2 */
    double *sin_tbl; /* length max_n / 2 */
};

struct OpaqueFFTSetupD {
    vDSP_Length max_log2n;
    double *cos_tbl;
    double *sin_tbl;
};

typedef struct OpaqueFFTSetup *FFTSetup;
typedef struct OpaqueFFTSetupD *FFTSetupD;

static int init_twiddles(vDSP_Length log2n, double **cos_out, double **sin_out) {
    if (log2n > 28) return -1;
    size_t half = (log2n == 0) ? 1 : ((size_t)1u << (log2n - 1));
    double *ct = (double *)malloc(half * sizeof(double));
    double *st = (double *)malloc(half * sizeof(double));
    if (!ct || !st) {
        free(ct);
        free(st);
        return -1;
    }
    double n = (double)((size_t)1u << log2n);
    for (size_t k = 0; k < half; ++k) {
        double ang = KIDO_TWO_PI * (double)k / n;
        ct[k] = cos(ang);
        st[k] = sin(ang);
    }
    *cos_out = ct;
    *sin_out = st;
    return 0;
}

FFTSetup vDSP_create_fftsetup(vDSP_Length log2n, FFTRadix radix) {
    (void)radix;
    FFTSetup s = (FFTSetup)malloc(sizeof(*s));
    if (!s) return NULL;
    s->max_log2n = log2n;
    if (init_twiddles(log2n, &s->cos_tbl, &s->sin_tbl) != 0) {
        free(s);
        return NULL;
    }
    return s;
}

void vDSP_destroy_fftsetup(FFTSetup setup) {
    if (!setup) return;
    free(setup->cos_tbl);
    free(setup->sin_tbl);
    free(setup);
}

FFTSetupD vDSP_create_fftsetupD(vDSP_Length log2n, FFTRadix radix) {
    (void)radix;
    FFTSetupD s = (FFTSetupD)malloc(sizeof(*s));
    if (!s) return NULL;
    s->max_log2n = log2n;
    if (init_twiddles(log2n, &s->cos_tbl, &s->sin_tbl) != 0) {
        free(s);
        return NULL;
    }
    return s;
}

void vDSP_destroy_fftsetupD(FFTSetupD setup) {
    if (!setup) return;
    free(setup->cos_tbl);
    free(setup->sin_tbl);
    free(setup);
}

static void fft_zip_core_f(float *re, float *im, vDSP_Stride ic,
                           vDSP_Length log2n, FFTDirection dir,
                           vDSP_Length max_log2n, const double *cos_tbl, const double *sin_tbl) {
    if (log2n == 0) return;
    const size_t n = (size_t)1u << log2n;

    /* Bit-reversal permutation. */
    for (size_t i = 1, j = 0; i < n; ++i) {
        size_t bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) {
            vDSP_Stride ii = (vDSP_Stride)i * ic;
            vDSP_Stride jj = (vDSP_Stride)j * ic;
            float tr = re[ii]; re[ii] = re[jj]; re[jj] = tr;
            float ti = im[ii]; im[ii] = im[jj]; im[jj] = ti;
        }
    }

    const double sign = (dir >= 0) ? -1.0 : 1.0;
    const size_t tbl_shift = (max_log2n >= log2n) ? (max_log2n - log2n) : 0;

    for (size_t len = 2; len <= n; len <<= 1) {
        size_t half = len >> 1;
        size_t step = (n / len) << tbl_shift;
        for (size_t i = 0; i < n; i += len) {
            for (size_t j = 0; j < half; ++j) {
                double wr, wi;
                if (max_log2n >= log2n && cos_tbl && sin_tbl) {
                    wr = cos_tbl[j * step];
                    wi = sign * sin_tbl[j * step];
                } else {
                    double ang = sign * KIDO_TWO_PI * (double)j / (double)len;
                    wr = cos(ang);
                    wi = sin(ang);
                }
                vDSP_Stride u_idx = (vDSP_Stride)(i + j) * ic;
                vDSP_Stride v_idx = (vDSP_Stride)(i + j + half) * ic;
                double ur = re[u_idx], ui = im[u_idx];
                double vr = re[v_idx], vi = im[v_idx];
                double tr = wr * vr - wi * vi;
                double ti = wr * vi + wi * vr;
                re[u_idx] = (float)(ur + tr);
                im[u_idx] = (float)(ui + ti);
                re[v_idx] = (float)(ur - tr);
                im[v_idx] = (float)(ui - ti);
            }
        }
    }
}

static void fft_zip_core_d(double *re, double *im, vDSP_Stride ic,
                           vDSP_Length log2n, FFTDirection dir,
                           vDSP_Length max_log2n, const double *cos_tbl, const double *sin_tbl) {
    if (log2n == 0) return;
    const size_t n = (size_t)1u << log2n;

    for (size_t i = 1, j = 0; i < n; ++i) {
        size_t bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) {
            vDSP_Stride ii = (vDSP_Stride)i * ic;
            vDSP_Stride jj = (vDSP_Stride)j * ic;
            double tr = re[ii]; re[ii] = re[jj]; re[jj] = tr;
            double ti = im[ii]; im[ii] = im[jj]; im[jj] = ti;
        }
    }

    const double sign = (dir >= 0) ? -1.0 : 1.0;
    const size_t tbl_shift = (max_log2n >= log2n) ? (max_log2n - log2n) : 0;

    for (size_t len = 2; len <= n; len <<= 1) {
        size_t half = len >> 1;
        size_t step = (n / len) << tbl_shift;
        for (size_t i = 0; i < n; i += len) {
            for (size_t j = 0; j < half; ++j) {
                double wr, wi;
                if (max_log2n >= log2n && cos_tbl && sin_tbl) {
                    wr = cos_tbl[j * step];
                    wi = sign * sin_tbl[j * step];
                } else {
                    double ang = sign * KIDO_TWO_PI * (double)j / (double)len;
                    wr = cos(ang);
                    wi = sin(ang);
                }
                vDSP_Stride u_idx = (vDSP_Stride)(i + j) * ic;
                vDSP_Stride v_idx = (vDSP_Stride)(i + j + half) * ic;
                double ur = re[u_idx], ui = im[u_idx];
                double vr = re[v_idx], vi = im[v_idx];
                double tr = wr * vr - wi * vi;
                double ti = wr * vi + wi * vr;
                re[u_idx] = ur + tr;
                im[u_idx] = ui + ti;
                re[v_idx] = ur - tr;
                im[v_idx] = ui - ti;
            }
        }
    }
}

void vDSP_fft_zip(FFTSetup setup, const DSPSplitComplex *C, vDSP_Stride IC,
                  vDSP_Length log2n, FFTDirection direction) {
    if (!C) return;
    fft_zip_core_f(C->realp, C->imagp, IC, log2n, direction,
                   setup ? setup->max_log2n : 0,
                   setup ? setup->cos_tbl : NULL,
                   setup ? setup->sin_tbl : NULL);
}

void vDSP_fft_zipD(FFTSetupD setup, const DSPDoubleSplitComplex *C, vDSP_Stride IC,
                   vDSP_Length log2n, FFTDirection direction) {
    if (!C) return;
    fft_zip_core_d(C->realp, C->imagp, IC, log2n, direction,
                   setup ? setup->max_log2n : 0,
                   setup ? setup->cos_tbl : NULL,
                   setup ? setup->sin_tbl : NULL);
}

void vDSP_fft_zrip(FFTSetup setup, const DSPSplitComplex *C, vDSP_Stride IC,
                   vDSP_Length log2n, FFTDirection direction) {
    if (!C) return;
    float *re = C->realp;
    float *im = C->imagp;
    if (log2n == 0) {
        if (direction >= 0) re[0] *= 2.0f;
        return;
    }
    if (log2n == 1) {
        double a = re[0], b = im[0];
        if (direction >= 0) {
            re[0] = (float)(2.0 * (a + b));
            im[0] = (float)(2.0 * (a - b));
        } else {
            re[0] = (float)(a + b);
            im[0] = (float)(a - b);
        }
        return;
    }

    const size_t half = (size_t)1u << (log2n - 1);
    const size_t n = half << 1;
    const vDSP_Length max_l = setup ? setup->max_log2n : 0;
    const double *ct = setup ? setup->cos_tbl : NULL;
    const double *st = setup ? setup->sin_tbl : NULL;
    const size_t shift = (max_l >= log2n) ? (max_l - log2n) : 0;

    if (direction >= 0) {
        fft_zip_core_f(re, im, IC, log2n - 1, +1, max_l, ct, st);
        double r0 = re[0], i0 = im[0];
        re[0] = (float)(2.0 * (r0 + i0));
        im[0] = (float)(2.0 * (r0 - i0));
        for (size_t k = 1; k <= half / 2; ++k) {
            size_t k2 = half - k;
            vDSP_Stride i1 = (vDSP_Stride)k * IC;
            vDSP_Stride i2 = (vDSP_Stride)k2 * IC;
            double zr1 = re[i1], zi1 = im[i1];
            double zr2 = re[i2], zi2 = im[i2];
            double c, s;
            if (max_l >= log2n && ct && st) {
                c = ct[k << shift];
                s = st[k << shift];
            } else {
                double ang = KIDO_TWO_PI * (double)k / (double)n;
                c = cos(ang);
                s = sin(ang);
            }
            double e_re = zr1 + zr2;
            double e_im = zi1 - zi2;
            double o_re = zi1 + zi2;
            double o_im = zr2 - zr1;
            double t_re = c * o_re + s * o_im;
            double t_im = c * o_im - s * o_re;
            re[i1] = (float)(e_re + t_re);
            im[i1] = (float)(e_im + t_im);
            if (k != k2) {
                re[i2] = (float)(e_re - t_re);
                im[i2] = (float)(-e_im + t_im);
            }
        }
    } else {
        double h0 = re[0], hm = im[0];
        re[0] = (float)(h0 + hm);
        im[0] = (float)(h0 - hm);
        for (size_t k = 1; k <= half / 2; ++k) {
            size_t k2 = half - k;
            vDSP_Stride i1 = (vDSP_Stride)k * IC;
            vDSP_Stride i2 = (vDSP_Stride)k2 * IC;
            double hr1 = re[i1], hi1 = im[i1];
            double hr2 = re[i2], hi2 = im[i2];
            double c, s;
            if (max_l >= log2n && ct && st) {
                c = ct[k << shift];
                s = st[k << shift];
            } else {
                double ang = KIDO_TWO_PI * (double)k / (double)n;
                c = cos(ang);
                s = sin(ang);
            }
            double a_re = hr1 + hr2;
            double a_im = hi1 - hi2;
            double d_re = hr1 - hr2;
            double d_im = hi1 + hi2;
            double b_re = c * d_re - s * d_im;
            double b_im = s * d_re + c * d_im;
            re[i1] = (float)(a_re - b_im);
            im[i1] = (float)(a_im + b_re);
            if (k != k2) {
                re[i2] = (float)(a_re + b_im);
                im[i2] = (float)(-a_im + b_re);
            }
        }
        fft_zip_core_f(re, im, IC, log2n - 1, -1, max_l, ct, st);
    }
}

void vDSP_fft_zripD(FFTSetupD setup, const DSPDoubleSplitComplex *C, vDSP_Stride IC,
                    vDSP_Length log2n, FFTDirection direction) {
    if (!C) return;
    double *re = C->realp;
    double *im = C->imagp;
    if (log2n == 0) {
        if (direction >= 0) re[0] *= 2.0;
        return;
    }
    if (log2n == 1) {
        double a = re[0], b = im[0];
        if (direction >= 0) {
            re[0] = 2.0 * (a + b);
            im[0] = 2.0 * (a - b);
        } else {
            re[0] = a + b;
            im[0] = a - b;
        }
        return;
    }

    const size_t half = (size_t)1u << (log2n - 1);
    const size_t n = half << 1;
    const vDSP_Length max_l = setup ? setup->max_log2n : 0;
    const double *ct = setup ? setup->cos_tbl : NULL;
    const double *st = setup ? setup->sin_tbl : NULL;
    const size_t shift = (max_l >= log2n) ? (max_l - log2n) : 0;

    if (direction >= 0) {
        fft_zip_core_d(re, im, IC, log2n - 1, +1, max_l, ct, st);
        double r0 = re[0], i0 = im[0];
        re[0] = 2.0 * (r0 + i0);
        im[0] = 2.0 * (r0 - i0);
        for (size_t k = 1; k <= half / 2; ++k) {
            size_t k2 = half - k;
            vDSP_Stride i1 = (vDSP_Stride)k * IC;
            vDSP_Stride i2 = (vDSP_Stride)k2 * IC;
            double zr1 = re[i1], zi1 = im[i1];
            double zr2 = re[i2], zi2 = im[i2];
            double c, s;
            if (max_l >= log2n && ct && st) {
                c = ct[k << shift];
                s = st[k << shift];
            } else {
                double ang = KIDO_TWO_PI * (double)k / (double)n;
                c = cos(ang);
                s = sin(ang);
            }
            double e_re = zr1 + zr2;
            double e_im = zi1 - zi2;
            double o_re = zi1 + zi2;
            double o_im = zr2 - zr1;
            double t_re = c * o_re + s * o_im;
            double t_im = c * o_im - s * o_re;
            re[i1] = e_re + t_re;
            im[i1] = e_im + t_im;
            if (k != k2) {
                re[i2] = e_re - t_re;
                im[i2] = -e_im + t_im;
            }
        }
    } else {
        double h0 = re[0], hm = im[0];
        re[0] = h0 + hm;
        im[0] = h0 - hm;
        for (size_t k = 1; k <= half / 2; ++k) {
            size_t k2 = half - k;
            vDSP_Stride i1 = (vDSP_Stride)k * IC;
            vDSP_Stride i2 = (vDSP_Stride)k2 * IC;
            double hr1 = re[i1], hi1 = im[i1];
            double hr2 = re[i2], hi2 = im[i2];
            double c, s;
            if (max_l >= log2n && ct && st) {
                c = ct[k << shift];
                s = st[k << shift];
            } else {
                double ang = KIDO_TWO_PI * (double)k / (double)n;
                c = cos(ang);
                s = sin(ang);
            }
            double a_re = hr1 + hr2;
            double a_im = hi1 - hi2;
            double d_re = hr1 - hr2;
            double d_im = hi1 + hi2;
            double b_re = c * d_re - s * d_im;
            double b_im = s * d_re + c * d_im;
            re[i1] = a_re - b_im;
            im[i1] = a_im + b_re;
            if (k != k2) {
                re[i2] = a_re + b_im;
                im[i2] = -a_im + b_re;
            }
        }
        fft_zip_core_d(re, im, IC, log2n - 1, -1, max_l, ct, st);
    }
}

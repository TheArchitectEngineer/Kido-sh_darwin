/* SPDX-License-Identifier: Apache-2.0
 * Copyright (c) 2026 The kido authors
 *
 * Clean-room BNNS header matching macOS Accelerate BNNS ABI.
 */

#ifndef _KIDO_BNNS_H_
#define _KIDO_BNNS_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define BNNS_MAX_TENSOR_DIMENSION 8

typedef uint32_t BNNSDataType;
enum {
    BNNSDataTypeFloatBit         = 0x10000u,
    BNNSDataTypeFloat16          = 0x10010u,
    BNNSDataTypeFloat32          = 0x10020u,
    BNNSDataTypeBFloat16         = 0x18010u,
    BNNSDataTypeIntBit           = 0x20000u,
    BNNSDataTypeInt8             = 0x20008u,
    BNNSDataTypeInt16            = 0x20010u,
    BNNSDataTypeInt32            = 0x20020u,
    BNNSDataTypeInt64            = 0x20040u,
    BNNSDataTypeUIntBit          = 0x40000u,
    BNNSDataTypeUInt8            = 0x40008u,
    BNNSDataTypeUInt16           = 0x40010u,
    BNNSDataTypeUInt32           = 0x40020u,
    BNNSDataTypeUInt64           = 0x40040u,
    BNNSDataTypeIndexedBit       = 0x80000u,
    BNNSDataTypeMiscellaneousBit = 0x100000u,
    BNNSDataTypeBoolean          = 0x100008u
};

typedef uint32_t BNNSDataLayout;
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
    BNNSDataLayout8DFirstMajor      = 0x88001u
};

typedef uint32_t BNNSNDArrayFlags;
enum {
    BNNSNDArrayFlagBackpropSet        = 0u,
    BNNSNDArrayFlagBackpropAccumulate = 1u
};

typedef uint32_t BNNSFlags;
enum {
    BNNSFlagsUseClientPtr = 0x0001u
};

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

BNNSFilter BNNSFilterCreateLayerBroadcastMatMul(
    const BNNSLayerParametersBroadcastMatMul *layer_params,
    const BNNSFilterParameters *filter_params);

int BNNSFilterApplyTwoInput(BNNSFilter filter, const void *inA, const void *inB, void *out);

void BNNSFilterDestroy(BNNSFilter filter);

#ifdef __cplusplus
}
#endif

#endif /* _KIDO_BNNS_H_ */

/* SPDX-License-Identifier: Apache-2.0
 * Copyright (c) 2026 The kido authors
 *
 * Clean-room public Metal.framework Objective-C header matching KidoDarwin's
 * open-source Metal.framework ABI.
 */

#ifndef _KIDO_METAL_H_
#define _KIDO_METAL_H_

#ifdef __OBJC__
#import <Foundation/Foundation.h>
#endif
#include <dispatch/dispatch.h>
#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t MTLGPUAddress;

typedef struct {
    unsigned long x, y, z;
} MTLOrigin;

typedef struct {
    unsigned long width, height, depth;
} MTLSize;

typedef struct {
    MTLOrigin origin;
    MTLSize size;
} MTLRegion;

typedef struct {
    unsigned long size;
    unsigned long align;
} MTLSizeAndAlign;

typedef struct MTLResourceID {
    uint64_t _impl;
} MTLResourceID;

static inline MTLOrigin MTLOriginMake(unsigned long x, unsigned long y, unsigned long z) {
    MTLOrigin o = { x, y, z };
    return o;
}

static inline MTLSize MTLSizeMake(unsigned long width, unsigned long height, unsigned long depth) {
    MTLSize s = { width, height, depth };
    return s;
}

static inline MTLRegion MTLRegionMake1D(unsigned long x, unsigned long width) {
    MTLRegion r = { { x, 0, 0 }, { width, 1, 1 } };
    return r;
}

static inline MTLRegion MTLRegionMake2D(unsigned long x, unsigned long y,
                                        unsigned long width, unsigned long height) {
    MTLRegion r = { { x, y, 0 }, { width, height, 1 } };
    return r;
}

static inline MTLRegion MTLRegionMake3D(unsigned long x, unsigned long y, unsigned long z,
                                        unsigned long width, unsigned long height, unsigned long depth) {
    MTLRegion r = { { x, y, z }, { width, height, depth } };
    return r;
}

#ifdef __OBJC__

typedef NS_ENUM(NSUInteger, MTLPurgeableState) {
    MTLPurgeableStateKeepCurrent = 1,
    MTLPurgeableStateNonVolatile = 2,
    MTLPurgeableStateVolatile    = 3,
    MTLPurgeableStateEmpty       = 4,
};

typedef NS_ENUM(NSUInteger, MTLCPUCacheMode) {
    MTLCPUCacheModeDefaultCache  = 0,
    MTLCPUCacheModeWriteCombined = 1,
};

typedef NS_ENUM(NSUInteger, MTLStorageMode) {
    MTLStorageModeShared     = 0,
    MTLStorageModeManaged    = 1,
    MTLStorageModePrivate    = 2,
    MTLStorageModeMemoryless = 3,
};

typedef NS_ENUM(NSUInteger, MTLHazardTrackingMode) {
    MTLHazardTrackingModeDefault   = 0,
    MTLHazardTrackingModeUntracked = 1,
    MTLHazardTrackingModeTracked   = 2,
};

typedef NS_OPTIONS(NSUInteger, MTLResourceOptions) {
    MTLResourceCPUCacheModeDefaultCache    = 0UL << 0,
    MTLResourceCPUCacheModeWriteCombined   = 1UL << 0,
    MTLResourceStorageModeShared           = 0UL << 4,
    MTLResourceStorageModeManaged          = 1UL << 4,
    MTLResourceStorageModePrivate          = 2UL << 4,
    MTLResourceStorageModeMemoryless       = 3UL << 4,
    MTLResourceHazardTrackingModeDefault   = 0UL << 8,
    MTLResourceHazardTrackingModeUntracked = 1UL << 8,
    MTLResourceHazardTrackingModeTracked   = 2UL << 8,
};

typedef NS_ENUM(NSInteger, MTLGPUFamily) {
    MTLGPUFamilyApple1  = 1001,
    MTLGPUFamilyApple2  = 1002,
    MTLGPUFamilyApple3  = 1003,
    MTLGPUFamilyApple4  = 1004,
    MTLGPUFamilyApple5  = 1005,
    MTLGPUFamilyApple6  = 1006,
    MTLGPUFamilyApple7  = 1007,
    MTLGPUFamilyApple8  = 1008,
    MTLGPUFamilyApple9  = 1009,
    MTLGPUFamilyApple10 = 1010,
    MTLGPUFamilyMac1    = 2001,
    MTLGPUFamilyMac2    = 2002,
    MTLGPUFamilyCommon1 = 3001,
    MTLGPUFamilyCommon2 = 3002,
    MTLGPUFamilyCommon3 = 3003,
    MTLGPUFamilyMetal3  = 5001,
    MTLGPUFamilyMetal4  = 5002,
};

typedef NS_ENUM(NSUInteger, MTLCommandBufferStatus) {
    MTLCommandBufferStatusNotEnqueued = 0,
    MTLCommandBufferStatusEnqueued    = 1,
    MTLCommandBufferStatusCommitted   = 2,
    MTLCommandBufferStatusScheduled   = 3,
    MTLCommandBufferStatusCompleted   = 4,
    MTLCommandBufferStatusError       = 5,
};

typedef NS_ENUM(NSUInteger, MTLDispatchType) {
    MTLDispatchTypeSerial     = 0,
    MTLDispatchTypeConcurrent = 1,
};

typedef NS_ENUM(NSUInteger, MTLDataType) {
    MTLDataTypeNone   = 0,
    MTLDataTypeStruct = 1,
    MTLDataTypeArray  = 2,
    MTLDataTypeFloat  = 3,
    MTLDataTypeHalf   = 16,
    MTLDataTypeInt    = 29,
    MTLDataTypeUInt   = 33,
    MTLDataTypeShort  = 37,
    MTLDataTypeUShort = 41,
    MTLDataTypeChar   = 45,
    MTLDataTypeUChar  = 49,
    MTLDataTypeBool   = 53,
    MTLDataTypeLong   = 81,
    MTLDataTypeULong  = 85,
    MTLDataTypeBFloat = 121,
};

typedef NS_ENUM(NSUInteger, MTLLanguageVersion) {
    MTLLanguageVersion2_4 = (2 << 16) + 4,
    MTLLanguageVersion3_0 = (3 << 16) + 0,
    MTLLanguageVersion3_1 = (3 << 16) + 1,
    MTLLanguageVersion3_2 = (3 << 16) + 2,
    MTLLanguageVersion4_0 = (4 << 16) + 0,
};

@protocol MTLDevice;
@protocol MTLBuffer;
@protocol MTLCommandQueue;
@protocol MTLCommandBuffer;
@protocol MTLCommandEncoder;
@protocol MTLComputeCommandEncoder;
@protocol MTLBlitCommandEncoder;
@protocol MTLLibrary;
@protocol MTLFunction;
@protocol MTLComputePipelineState;
@protocol MTLEvent;
@protocol MTLSharedEvent;
@protocol MTLFence;

typedef void (^MTLDeviceNotificationHandler)(id<MTLDevice> device, NSString *notifyName);
typedef void (^MTLCommandBufferHandler)(id<MTLCommandBuffer> commandBuffer);

extern NSString *const MTLLibraryErrorDomain;
extern NSString *const MTLCommandBufferErrorDomain;
extern NSString *const MTLCommandBufferEncoderInfoErrorKey;
extern NSString *const MTLDeviceErrorDomain;
extern NSString *const MTLDeviceWasAddedNotification;
extern NSString *const MTLDeviceRemovalRequestedNotification;
extern NSString *const MTLDeviceWasRemovedNotification;

extern id<MTLDevice> MTLCreateSystemDefaultDevice(void);
extern NSArray<id<MTLDevice>> *MTLCopyAllDevices(void);
extern NSArray<id<MTLDevice>> *MTLCopyAllDevicesWithObserver(id *observer, MTLDeviceNotificationHandler handler);
extern void MTLRemoveDeviceObserver(id observer);

@interface MTLCompileOptions : NSObject <NSCopying>
@property (nonatomic, copy) NSDictionary *preprocessorMacros;
@property (nonatomic) BOOL fastMathEnabled;
@property (nonatomic) MTLLanguageVersion languageVersion;
@end

@interface MTLFunctionConstantValues : NSObject <NSCopying>
- (void)setConstantValue:(const void *)value type:(MTLDataType)type atIndex:(NSUInteger)index;
- (void)setConstantValues:(const void *)values type:(MTLDataType)type withRange:(NSRange)range;
- (void)setConstantValue:(const void *)value type:(MTLDataType)type withName:(NSString *)name;
- (void)reset;
@end

@interface MTLComputePipelineDescriptor : NSObject <NSCopying>
@property (nonatomic, copy) NSString *label;
@property (nonatomic, retain) id<MTLFunction> computeFunction;
@property (nonatomic) BOOL threadGroupSizeIsMultipleOfThreadExecutionWidth;
@property (nonatomic) NSUInteger maxTotalThreadsPerThreadgroup;
- (void)reset;
@end

@interface MTLCommandBufferDescriptor : NSObject <NSCopying>
@property (nonatomic) BOOL retainedReferences;
@end

@interface MTLCommandQueueDescriptor : NSObject <NSCopying>
@property (nonatomic) NSUInteger maxCommandBufferCount;
@end

@interface MTLFunctionDescriptor : NSObject <NSCopying>
+ (MTLFunctionDescriptor *)functionDescriptor;
@property (nonatomic, copy) NSString *name;
@property (nonatomic, copy) NSString *specializedName;
@property (nonatomic, copy) MTLFunctionConstantValues *constantValues;
@end

@interface MTLComputePassDescriptor : NSObject <NSCopying>
+ (MTLComputePassDescriptor *)computePassDescriptor;
@property (nonatomic) MTLDispatchType dispatchType;
@end

@interface MTLBlitPassDescriptor : NSObject <NSCopying>
+ (MTLBlitPassDescriptor *)blitPassDescriptor;
@end

@interface MTLArchitecture : NSObject <NSCopying>
@property (readonly) NSString *name;
@end

@interface MTLSharedEventListener : NSObject
- (instancetype)init;
- (instancetype)initWithDispatchQueue:(dispatch_queue_t)dispatchQueue;
@property (readonly) dispatch_queue_t dispatchQueue;
+ (MTLSharedEventListener *)sharedListener;
@end

@interface MTLSharedEventHandle : NSObject
@property (readonly) NSString *label;
@end

@interface MTLCaptureDescriptor : NSObject <NSCopying>
@property (nonatomic, retain) id captureObject;
@property (nonatomic) NSInteger destination;
@property (nonatomic, copy) NSURL *outputURL;
@end

@interface MTLCaptureManager : NSObject
+ (MTLCaptureManager *)sharedCaptureManager;
- (BOOL)startCaptureWithDescriptor:(MTLCaptureDescriptor *)descriptor error:(NSError **)error;
- (void)stopCapture;
@property (nonatomic, readonly) BOOL isCapturing;
@end

@protocol MTLAllocation <NSObject>
@end

@protocol MTLResource <MTLAllocation>
@property (copy) NSString *label;
@property (readonly) id<MTLDevice> device;
@end

@protocol MTLBuffer <MTLResource>
@property (readonly) NSUInteger length;
- (void *)contents;
- (void)didModifyRange:(NSRange)range;
- (uint64_t)gpuAddress;
@end

@protocol MTLFunction <NSObject>
@property (readonly) NSString *name;
@property (readonly) id<MTLDevice> device;
@end

@protocol MTLLibrary <NSObject>
@property (readonly) id<MTLDevice> device;
@property (readonly) NSArray<NSString *> *functionNames;
- (id<MTLFunction>)newFunctionWithName:(NSString *)functionName;
- (id<MTLFunction>)newFunctionWithName:(NSString *)name constantValues:(MTLFunctionConstantValues *)constantValues error:(NSError **)error;
@end

@protocol MTLComputePipelineState <MTLAllocation>
@property (readonly) id<MTLDevice> device;
@property (readonly) NSUInteger maxTotalThreadsPerThreadgroup;
@property (readonly) NSUInteger threadExecutionWidth;
@property (readonly) NSUInteger staticThreadgroupMemoryLength;
@end

@protocol MTLCommandEncoder <NSObject>
@property (readonly) id<MTLDevice> device;
@property (copy) NSString *label;
- (void)endEncoding;
@end

@protocol MTLComputeCommandEncoder <MTLCommandEncoder>
- (void)setComputePipelineState:(id<MTLComputePipelineState>)state;
- (void)setBuffer:(id<MTLBuffer>)buffer offset:(NSUInteger)offset atIndex:(NSUInteger)index;
- (void)setBytes:(const void *)bytes length:(NSUInteger)length atIndex:(NSUInteger)index;
- (void)setThreadgroupMemoryLength:(NSUInteger)length atIndex:(NSUInteger)index;
- (void)dispatchThreadgroups:(MTLSize)threadgroupsPerGrid threadsPerThreadgroup:(MTLSize)threadsPerThreadgroup;
- (void)dispatchThreads:(MTLSize)threadsPerGrid threadsPerThreadgroup:(MTLSize)threadsPerThreadgroup;
@end

@protocol MTLBlitCommandEncoder <MTLCommandEncoder>
- (void)copyFromBuffer:(id<MTLBuffer>)sourceBuffer sourceOffset:(NSUInteger)sourceOffset
              toBuffer:(id<MTLBuffer>)destinationBuffer destinationOffset:(NSUInteger)destinationOffset
                  size:(NSUInteger)size;
- (void)fillBuffer:(id<MTLBuffer>)buffer range:(NSRange)range value:(uint8_t)value;
@end

@protocol MTLEvent <NSObject>
@property (readonly) id<MTLDevice> device;
@property (copy) NSString *label;
@end

@protocol MTLSharedEvent <MTLEvent>
@property (readwrite) uint64_t signaledValue;
- (MTLSharedEventHandle *)newSharedEventHandle;
@end

@protocol MTLFence <NSObject>
@property (readonly) id<MTLDevice> device;
@property (copy) NSString *label;
@end

@protocol MTLCommandBuffer <NSObject>
@property (readonly) id<MTLDevice> device;
@property (readonly) id<MTLCommandQueue> commandQueue;
@property (readonly) MTLCommandBufferStatus status;
@property (readonly) NSError *error;
- (void)enqueue;
- (void)commit;
- (void)waitUntilScheduled;
- (void)waitUntilCompleted;
- (void)addCompletedHandler:(MTLCommandBufferHandler)block;
- (id<MTLComputeCommandEncoder>)computeCommandEncoder;
- (id<MTLBlitCommandEncoder>)blitCommandEncoder;
- (void)encodeSignalEvent:(id<MTLEvent>)event value:(uint64_t)value;
- (void)encodeWaitForEvent:(id<MTLEvent>)event value:(uint64_t)value;
@end

@protocol MTLCommandQueue <NSObject>
@property (readonly) id<MTLDevice> device;
@property (copy) NSString *label;
- (id<MTLCommandBuffer>)commandBuffer;
- (id<MTLCommandBuffer>)commandBufferWithUnretainedReferences;
@end

@protocol MTLDevice <NSObject>
@property (readonly) NSString *name;
@property (readonly) uint64_t registryID;
@property (readonly) MTLSize maxThreadsPerThreadgroup;
@property (readonly) BOOL hasUnifiedMemory;
@property (readonly) uint64_t recommendedMaxWorkingSetSize;
@property (readonly) uint64_t maxBufferLength;
@property (readonly) uint64_t currentAllocatedSize;
@property (readonly) MTLArchitecture *architecture;
- (BOOL)supportsFamily:(MTLGPUFamily)gpuFamily;
- (id<MTLCommandQueue>)newCommandQueue;
- (id<MTLCommandQueue>)newCommandQueueWithMaxCommandBufferCount:(NSUInteger)maxCommandBufferCount;
- (id<MTLBuffer>)newBufferWithLength:(NSUInteger)length options:(MTLResourceOptions)options;
- (id<MTLBuffer>)newBufferWithBytes:(const void *)pointer length:(NSUInteger)length options:(MTLResourceOptions)options;
- (id<MTLBuffer>)newBufferWithBytesNoCopy:(void *)pointer length:(NSUInteger)length options:(MTLResourceOptions)options deallocator:(void (^)(void *pointer, NSUInteger length))deallocator;
- (id<MTLLibrary>)newLibraryWithSource:(NSString *)source options:(MTLCompileOptions *)options error:(NSError **)error;
- (id<MTLLibrary>)newLibraryWithData:(dispatch_data_t)data error:(NSError **)error;
- (id<MTLLibrary>)newLibraryWithFile:(NSString *)filepath error:(NSError **)error;
- (id<MTLLibrary>)newLibraryWithURL:(NSURL *)url error:(NSError **)error;
- (id<MTLComputePipelineState>)newComputePipelineStateWithFunction:(id<MTLFunction>)computeFunction error:(NSError **)error;
- (id<MTLComputePipelineState>)newComputePipelineStateWithDescriptor:(MTLComputePipelineDescriptor *)descriptor options:(NSUInteger)options reflection:(id *)reflection error:(NSError **)error;
- (id<MTLEvent>)newEvent;
- (id<MTLSharedEvent>)newSharedEvent;
- (id<MTLFence>)newFence;
@end

#endif /* __OBJC__ */

#ifdef __cplusplus
}
#endif

#endif /* _KIDO_METAL_H_ */

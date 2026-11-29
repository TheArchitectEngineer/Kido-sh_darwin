/*
 * Copyright (c) 2026 The kido authors
 * SPDX-License-Identifier: Apache-2.0
 */
#pragma once

#import <Foundation/Foundation.h>
#include <CoreFoundation/CoreFoundation.h>
#include <Block.h>
#include <pthread.h>
#include <stdint.h>
#include "kmtl_proto.h"

#define KCA_EXPORT __attribute__((visibility("default")))

#ifdef __cplusplus
extern "C" {
#endif

KCA_EXPORT CFTimeInterval CACurrentMediaTime(void);

#ifdef __cplusplus
}
#endif

typedef NSUInteger KidoMTLPixelFormat;

enum {
    KidoMTLPixelFormatBGRA8Unorm = 80,
};

extern id MTLCreateSystemDefaultDevice(void);

@protocol MTLDrawable;
typedef void (^MTLDrawablePresentedHandler)(id<MTLDrawable> drawable);

@protocol MTLDrawable <NSObject>
- (void)present;
- (void)presentAtTime:(CFTimeInterval)presentationTime;
- (void)presentAfterMinimumDuration:(CFTimeInterval)duration;
- (void)addPresentedHandler:(MTLDrawablePresentedHandler)block;
@property (readonly) CFTimeInterval presentedTime;
@property (readonly) NSUInteger drawableID;
@end

@class CAMetalLayer;

@protocol CAMetalDrawable <MTLDrawable>
@property (readonly) id texture;
@property (readonly) CAMetalLayer *layer;
@end

@protocol KidoMTLDrawableSPI <MTLDrawable>
- (uint64_t)kidoSurfaceHandle;
- (uint64_t)kidoDrawableID;
- (BOOL)kidoMarkScheduledForPresent;
- (BOOL)kidoHasPresentedHandlers;
- (void)kidoInvokePresentedHandlersWithTime:(double)presentedTime;
@end

@interface NSObject (KidoMetalDisplaySPI)
- (BOOL)kidoSupportsDisplay;
- (uint64_t)kidoCreateSurfaceWithWidth:(uint32_t)width
                                height:(uint32_t)height
                           pixelFormat:(NSUInteger)pixelFormat
                         drawableCount:(uint32_t)drawableCount
                       framebufferOnly:(BOOL)framebufferOnly
                    displaySyncEnabled:(BOOL)displaySync
                               outInfo:(struct kmtl_surface_info *)outInfo;
- (void)kidoDestroySurface:(uint64_t)surfaceId;
- (BOOL)kidoConfigureSurface:(uint64_t)surfaceId
                       width:(uint32_t)width
                      height:(uint32_t)height
                 pixelFormat:(NSUInteger)pixelFormat
               drawableCount:(uint32_t)drawableCount
             framebufferOnly:(BOOL)framebufferOnly
          displaySyncEnabled:(BOOL)displaySync
                   queryOnly:(BOOL)queryOnly
                     outInfo:(struct kmtl_surface_info *)outInfo;
- (id)kidoAcquireDrawableForSurface:(uint64_t)surfaceId
                    framebufferOnly:(BOOL)framebufferOnly
                       allowTimeout:(BOOL)allowTimeout
                            outInfo:(struct kmtl_drawable_info *)outInfo;
- (BOOL)kidoPresentDrawableForSurface:(uint64_t)surfaceId
                           drawableId:(uint64_t)drawableId
                                flags:(uint32_t)flags
                         targetTimeNs:(uint64_t)targetTimeNs
                        minDurationNs:(uint64_t)minDurationNs
                   outPresentedTimeNs:(uint64_t *)outPresentedTimeNs
                        outStateFlags:(uint32_t *)outStateFlags;
@end

KCA_EXPORT
@interface CALayer : NSObject {
    CGRect _frame;
    CGRect _bounds;
    CGFloat _contentsScale;
    BOOL _opaque;
    BOOL _hidden;
    NSString *_name;
    CALayer *_superlayer;
    NSMutableArray *_sublayers;
    id _delegate;
}
+ (instancetype)layer;
@property (nonatomic) CGRect frame;
@property (nonatomic) CGRect bounds;
@property (nonatomic) CGFloat contentsScale;
@property (nonatomic, getter=isOpaque) BOOL opaque;
@property (nonatomic, getter=isHidden) BOOL hidden;
@property (nonatomic, copy) NSString *name;
@property (nonatomic, readonly) CALayer *superlayer;
@property (nonatomic, copy) NSArray *sublayers;
@property (nonatomic, assign) id delegate;
- (void)addSublayer:(CALayer *)layer;
- (void)removeFromSuperlayer;
- (void)setNeedsDisplay;
- (void)displayIfNeeded;
@end

KCA_EXPORT
@interface CAMetalLayer : CALayer {
    pthread_mutex_t _layerLock;
    id _device;
    id _surfaceDevice;
    uint64_t _surfaceHandle;
    NSUInteger _pixelFormat;
    BOOL _framebufferOnly;
    CGSize _drawableSize;
    BOOL _userSetDrawableSize;
    NSUInteger _maximumDrawableCount;
    BOOL _presentsWithTransaction;
    BOOL _displaySyncEnabled;
    BOOL _allowsNextDrawableTimeout;
    BOOL _wantsExtendedDynamicRangeContent;
    BOOL _dirty;
    struct kmtl_surface_info _lastInfo;
    uint32_t _lastStateFlags;
}
@property (nonatomic, retain) id device;
@property (nonatomic, readonly) id preferredDevice;
@property (nonatomic) NSUInteger pixelFormat;
@property (nonatomic) BOOL framebufferOnly;
@property (nonatomic) CGSize drawableSize;
@property (nonatomic) NSUInteger maximumDrawableCount;
@property (nonatomic) BOOL presentsWithTransaction;
@property (nonatomic) BOOL displaySyncEnabled;
@property (nonatomic) BOOL allowsNextDrawableTimeout;
@property (nonatomic) BOOL wantsExtendedDynamicRangeContent;
- (id<CAMetalDrawable>)nextDrawable;
- (BOOL)kidoWindowClosed;
- (CGSize)kidoWindowSize;
- (CGSize)kidoBackingSize;
- (BOOL)kidoRefreshDisplayState;
@end

@interface KidoCAMetalDrawable : NSObject <CAMetalDrawable, KidoMTLDrawableSPI> {
    id _device;
    CAMetalLayer *_layer;
    id _texture;
    uint64_t _surfaceHandle;
    uint64_t _drawableId;
    CFTimeInterval _presentedTime;
    int32_t _presented;
    int32_t _handlersFired;
    pthread_mutex_t _lock;
    MTLDrawablePresentedHandler *_handlers;
    size_t _handlerCount;
    size_t _handlerCap;
}
- (instancetype)initWithDevice:(id)device
                         layer:(CAMetalLayer *)layer
                       texture:(id)texture
                 surfaceHandle:(uint64_t)surfaceHandle
                    drawableID:(uint64_t)drawableId;
@end

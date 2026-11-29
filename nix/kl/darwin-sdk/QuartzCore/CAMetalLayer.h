/* SPDX-License-Identifier: Apache-2.0
 * Copyright (c) 2026 The kido authors
 *
 * Clean-room QuartzCore CAMetalLayer header for KidoDarwin darwin-sdk.
 */

#ifndef _KIDO_QUARTZCORE_CAMETALLAYER_H_
#define _KIDO_QUARTZCORE_CAMETALLAYER_H_

#include <QuartzCore/CALayer.h>

#ifdef __OBJC__
#import <Metal/Metal.h>

@class CAMetalLayer;

@protocol CAMetalDrawable <MTLDrawable>
@property (readonly) id<MTLTexture> texture;
@property (readonly) CAMetalLayer *layer;
@end

@interface CAMetalLayer : CALayer
@property (retain) id<MTLDevice> device;
@property (readonly) id<MTLDevice> preferredDevice;
@property MTLPixelFormat pixelFormat;
@property BOOL framebufferOnly;
@property CGSize drawableSize;
@property NSUInteger maximumDrawableCount;
@property BOOL presentsWithTransaction;
@property BOOL displaySyncEnabled;
@property BOOL allowsNextDrawableTimeout;
@property BOOL wantsExtendedDynamicRangeContent;
- (id<CAMetalDrawable>)nextDrawable;
- (BOOL)kidoWindowClosed;
- (CGSize)kidoWindowSize;
- (CGSize)kidoBackingSize;
- (BOOL)kidoRefreshDisplayState;
@end

#endif /* __OBJC__ */

#endif /* _KIDO_QUARTZCORE_CAMETALLAYER_H_ */

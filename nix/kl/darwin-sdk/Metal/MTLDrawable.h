/* SPDX-License-Identifier: Apache-2.0
 * Copyright (c) 2026 The kido authors
 *
 * Clean-room Metal MTLDrawable header for KidoDarwin darwin-sdk.
 */

#ifndef _KIDO_METAL_MTLDRAWABLE_H_
#define _KIDO_METAL_MTLDRAWABLE_H_

#include <CoreFoundation/CoreFoundation.h>
#ifdef __OBJC__
#import <Foundation/Foundation.h>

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

#endif /* __OBJC__ */

#endif /* _KIDO_METAL_MTLDRAWABLE_H_ */

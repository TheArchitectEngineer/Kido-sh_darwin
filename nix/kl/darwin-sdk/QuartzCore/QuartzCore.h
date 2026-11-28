/* SPDX-License-Identifier: Apache-2.0
 * Copyright (c) 2026 The kido authors
 *
 * Clean-room minimal QuartzCore umbrella header for KidoDarwin darwin-sdk.
 */

#ifndef _KIDO_QUARTZCORE_H_
#define _KIDO_QUARTZCORE_H_

#include <CoreFoundation/CoreFoundation.h>
#ifdef __OBJC__
#import <Foundation/Foundation.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef double CFTimeInterval;
extern CFTimeInterval CACurrentMediaTime(void);

#ifdef __cplusplus
}
#endif

#endif /* _KIDO_QUARTZCORE_H_ */

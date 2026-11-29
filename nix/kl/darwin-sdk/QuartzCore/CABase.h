/* SPDX-License-Identifier: Apache-2.0
 * Copyright (c) 2026 The kido authors
 *
 * Clean-room QuartzCore CABase header for KidoDarwin darwin-sdk.
 */

#ifndef _KIDO_QUARTZCORE_CABASE_H_
#define _KIDO_QUARTZCORE_CABASE_H_

#include <CoreFoundation/CoreFoundation.h>

#ifdef __cplusplus
#define CA_EXTERN extern "C"
#else
#define CA_EXTERN extern
#endif

CA_EXTERN CFTimeInterval CACurrentMediaTime(void);

#endif /* _KIDO_QUARTZCORE_CABASE_H_ */

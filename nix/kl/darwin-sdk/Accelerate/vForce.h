/* SPDX-License-Identifier: Apache-2.0
 * Copyright (c) 2026 The kido authors
 *
 * Clean-room vForce vectorized math header for KidoDarwin darwin-sdk.
 */

#ifndef _KIDO_VFORCE_H_
#define _KIDO_VFORCE_H_

#ifdef __cplusplus
extern "C" {
#endif

void vvexpf(float *y, const float *x, const int *n);
void vvexp(double *y, const double *x, const int *n);
void vvlogf(float *y, const float *x, const int *n);
void vvlog(double *y, const double *x, const int *n);
void vvlog1pf(float *y, const float *x, const int *n);
void vvlog1p(double *y, const double *x, const int *n);
void vvexpm1f(float *y, const float *x, const int *n);
void vvexpm1(double *y, const double *x, const int *n);
void vvpowf(float *z, const float *y, const float *x, const int *n);
void vvpow(double *z, const double *y, const double *x, const int *n);
void vvsqrtf(float *y, const float *x, const int *n);
void vvsqrt(double *y, const double *x, const int *n);
void vvrsqrtf(float *y, const float *x, const int *n);
void vvrsqrt(double *y, const double *x, const int *n);
void vvrecf(float *y, const float *x, const int *n);
void vvrec(double *y, const double *x, const int *n);
void vvsinf(float *y, const float *x, const int *n);
void vvsin(double *y, const double *x, const int *n);
void vvcosf(float *y, const float *x, const int *n);
void vvcos(double *y, const double *x, const int *n);
void vvtanf(float *y, const float *x, const int *n);
void vvtan(double *y, const double *x, const int *n);
void vvtanhf(float *y, const float *x, const int *n);
void vvtanh(double *y, const double *x, const int *n);
void vvsinhf(float *y, const float *x, const int *n);
void vvsinh(double *y, const double *x, const int *n);
void vvcoshf(float *y, const float *x, const int *n);
void vvcosh(double *y, const double *x, const int *n);
void vvsincosf(float *z, float *y, const float *x, const int *n);
void vvsincos(double *z, double *y, const double *x, const int *n);
void vvfabsf(float *y, const float *x, const int *n);
void vvfabs(double *y, const double *x, const int *n);
void vvceilf(float *y, const float *x, const int *n);
void vvceil(double *y, const double *x, const int *n);
void vvfloorf(float *y, const float *x, const int *n);
void vvfloor(double *y, const double *x, const int *n);

#ifdef __cplusplus
}
#endif

#endif /* _KIDO_VFORCE_H_ */

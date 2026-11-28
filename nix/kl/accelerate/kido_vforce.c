/* SPDX-License-Identifier: Apache-2.0
 * Copyright (c) 2026 The kido authors
 *
 * Clean-room vForce vectorized elementary math routines for KidoDarwin's
 * Accelerate.framework.
 */

#include <math.h>

#define DEFINE_VFORCE_UNARY_F(name, fn) \
    void name(float *y, const float *x, const int *n) { \
        int count = n ? *n : 0; \
        for (int i = 0; i < count; ++i) y[i] = fn(x[i]); \
    }

#define DEFINE_VFORCE_UNARY_D(name, fn) \
    void name(double *y, const double *x, const int *n) { \
        int count = n ? *n : 0; \
        for (int i = 0; i < count; ++i) y[i] = fn(x[i]); \
    }

DEFINE_VFORCE_UNARY_F(vvexpf, expf)
DEFINE_VFORCE_UNARY_D(vvexp, exp)
DEFINE_VFORCE_UNARY_F(vvlogf, logf)
DEFINE_VFORCE_UNARY_D(vvlog, log)
DEFINE_VFORCE_UNARY_F(vvlog1pf, log1pf)
DEFINE_VFORCE_UNARY_D(vvlog1p, log1p)
DEFINE_VFORCE_UNARY_F(vvexpm1f, expm1f)
DEFINE_VFORCE_UNARY_D(vvexpm1, expm1)
DEFINE_VFORCE_UNARY_F(vvsqrtf, sqrtf)
DEFINE_VFORCE_UNARY_D(vvsqrt, sqrt)
DEFINE_VFORCE_UNARY_F(vvsinf, sinf)
DEFINE_VFORCE_UNARY_D(vvsin, sin)
DEFINE_VFORCE_UNARY_F(vvcosf, cosf)
DEFINE_VFORCE_UNARY_D(vvcos, cos)
DEFINE_VFORCE_UNARY_F(vvtanf, tanf)
DEFINE_VFORCE_UNARY_D(vvtan, tan)
DEFINE_VFORCE_UNARY_F(vvtanhf, tanhf)
DEFINE_VFORCE_UNARY_D(vvtanh, tanh)
DEFINE_VFORCE_UNARY_F(vvsinhf, sinhf)
DEFINE_VFORCE_UNARY_D(vvsinh, sinh)
DEFINE_VFORCE_UNARY_F(vvcoshf, coshf)
DEFINE_VFORCE_UNARY_D(vvcosh, cosh)
DEFINE_VFORCE_UNARY_F(vvfabsf, fabsf)
DEFINE_VFORCE_UNARY_D(vvfabs, fabs)
DEFINE_VFORCE_UNARY_F(vvceilf, ceilf)
DEFINE_VFORCE_UNARY_D(vvceil, ceil)
DEFINE_VFORCE_UNARY_F(vvfloorf, floorf)
DEFINE_VFORCE_UNARY_D(vvfloor, floor)

void vvrsqrtf(float *y, const float *x, const int *n) {
    int count = n ? *n : 0;
    for (int i = 0; i < count; ++i) y[i] = 1.0f / sqrtf(x[i]);
}

void vvrsqrt(double *y, const double *x, const int *n) {
    int count = n ? *n : 0;
    for (int i = 0; i < count; ++i) y[i] = 1.0 / sqrt(x[i]);
}

void vvrecf(float *y, const float *x, const int *n) {
    int count = n ? *n : 0;
    for (int i = 0; i < count; ++i) y[i] = 1.0f / x[i];
}

void vvrec(double *y, const double *x, const int *n) {
    int count = n ? *n : 0;
    for (int i = 0; i < count; ++i) y[i] = 1.0 / x[i];
}

/* Note Apple vForce argument order: z[i] = pow(x[i], y[i]) where arg2 is exponent y, arg3 is base x. */
void vvpowf(float *z, const float *y, const float *x, const int *n) {
    int count = n ? *n : 0;
    for (int i = 0; i < count; ++i) z[i] = powf(x[i], y[i]);
}

void vvpow(double *z, const double *y, const double *x, const int *n) {
    int count = n ? *n : 0;
    for (int i = 0; i < count; ++i) z[i] = pow(x[i], y[i]);
}

/* z[i] = sin(x[i]), y[i] = cos(x[i]). */
void vvsincosf(float *z, float *y, const float *x, const int *n) {
    int count = n ? *n : 0;
    for (int i = 0; i < count; ++i) {
        float v = x[i];
        z[i] = sinf(v);
        y[i] = cosf(v);
    }
}

void vvsincos(double *z, double *y, const double *x, const int *n) {
    int count = n ? *n : 0;
    for (int i = 0; i < count; ++i) {
        double v = x[i];
        z[i] = sin(v);
        y[i] = cos(v);
    }
}

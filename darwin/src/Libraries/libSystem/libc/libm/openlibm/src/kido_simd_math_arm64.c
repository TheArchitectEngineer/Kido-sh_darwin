/*
 * Copyright (c) 2026 The kido authors
 * SPDX-License-Identifier: Apache-2.0
 */

/*
 * Apple Darwin ARM64 libsystem_m SIMD vector math entry points (__simd_*).
 *
 * Clang's ext_vector_type matches Apple's <simd/vector_types.h> AAPCS64
 * calling convention on arm64/arm64e (f2 in d0, f4/d2 in q0, f8/d4 in q0-q1,
 * f16/d8 in q0-q3). Each lane delegates to openlibm's scalar implementation.
 */

typedef float  kido_f2  __attribute__((ext_vector_type(2)));
typedef float  kido_f4  __attribute__((ext_vector_type(4)));
typedef float  kido_f8  __attribute__((ext_vector_type(8)));
typedef float  kido_f16 __attribute__((ext_vector_type(16)));
typedef double kido_d2  __attribute__((ext_vector_type(2)));
typedef double kido_d4  __attribute__((ext_vector_type(4)));
typedef double kido_d8  __attribute__((ext_vector_type(8)));

extern float  acosf(float);
extern double acos(double);
extern float  acoshf(float);
extern double acosh(double);
extern float  asinf(float);
extern double asin(double);
extern float  asinhf(float);
extern double asinh(double);
extern float  atanf(float);
extern double atan(double);
extern float  atan2f(float, float);
extern double atan2(double, double);
extern float  atanhf(float);
extern double atanh(double);
extern float  cbrtf(float);
extern double cbrt(double);
extern float  ceilf(float);
extern double ceil(double);
extern float  cosf(float);
extern double cos(double);
extern float  coshf(float);
extern double cosh(double);
extern float  erff(float);
extern double erf(double);
extern float  erfcf(float);
extern double erfc(double);
extern float  expf(float);
extern double exp(double);
extern float  exp2f(float);
extern double exp2(double);
extern float  expm1f(float);
extern double expm1(double);
extern float  floorf(float);
extern double floor(double);
extern float  fmaf(float, float, float);
extern double fma(double, double, double);
extern float  fmodf(float, float);
extern double fmod(double, double);
extern float  hypotf(float, float);
extern double hypot(double, double);
extern float  lgammaf(float);
extern double lgamma(double);
extern float  logf(float);
extern double log(double);
extern float  log10f(float);
extern double log10(double);
extern float  log1pf(float);
extern double log1p(double);
extern float  log2f(float);
extern double log2(double);
extern float  nextafterf(float, float);
extern double nextafter(double, double);
extern float  powf(float, float);
extern double pow(double, double);
extern float  remainderf(float, float);
extern double remainder(double, double);
extern float  rintf(float);
extern double rint(double);
extern float  roundf(float);
extern double round(double);
extern float  sinf(float);
extern double sin(double);
extern void   sincosf(float, float *, float *);
extern void   sincos(double, double *, double *);
extern float  sinhf(float);
extern double sinh(double);
extern float  tanf(float);
extern double tan(double);
extern float  tanhf(float);
extern double tanh(double);
extern float  tgammaf(float);
extern double tgamma(double);
extern float  truncf(float);
extern double trunc(double);

static inline float
kido_exp10f(float x)
{
    return powf(10.0f, x);
}

static inline double
kido_exp10(double x)
{
    return pow(10.0, x);
}

#define KIDO_SIMD_UNARY(name, fnf, fnd)                                         \
kido_f2 _simd_##name##_f2(kido_f2 x) {                                          \
    return (kido_f2){ fnf(x[0]), fnf(x[1]) };                                   \
}                                                                               \
kido_f4 _simd_##name##_f4(kido_f4 x) {                                          \
    return (kido_f4){ fnf(x[0]), fnf(x[1]), fnf(x[2]), fnf(x[3]) };             \
}                                                                               \
kido_f8 _simd_##name##_f8(kido_f8 x) {                                          \
    return (kido_f8){                                                           \
        fnf(x[0]), fnf(x[1]), fnf(x[2]), fnf(x[3]),                             \
        fnf(x[4]), fnf(x[5]), fnf(x[6]), fnf(x[7])                              \
    };                                                                          \
}                                                                               \
kido_f16 _simd_##name##_f16(kido_f16 x) {                                       \
    return (kido_f16){                                                          \
        fnf(x[0]),  fnf(x[1]),  fnf(x[2]),  fnf(x[3]),                          \
        fnf(x[4]),  fnf(x[5]),  fnf(x[6]),  fnf(x[7]),                          \
        fnf(x[8]),  fnf(x[9]),  fnf(x[10]), fnf(x[11]),                         \
        fnf(x[12]), fnf(x[13]), fnf(x[14]), fnf(x[15])                          \
    };                                                                          \
}                                                                               \
kido_d2 _simd_##name##_d2(kido_d2 x) {                                          \
    return (kido_d2){ fnd(x[0]), fnd(x[1]) };                                   \
}                                                                               \
kido_d4 _simd_##name##_d4(kido_d4 x) {                                          \
    return (kido_d4){ fnd(x[0]), fnd(x[1]), fnd(x[2]), fnd(x[3]) };             \
}                                                                               \
kido_d8 _simd_##name##_d8(kido_d8 x) {                                          \
    return (kido_d8){                                                           \
        fnd(x[0]), fnd(x[1]), fnd(x[2]), fnd(x[3]),                             \
        fnd(x[4]), fnd(x[5]), fnd(x[6]), fnd(x[7])                              \
    };                                                                          \
}

#define KIDO_SIMD_BINARY(name, fnf, fnd)                                        \
kido_f2 _simd_##name##_f2(kido_f2 a, kido_f2 b) {                               \
    return (kido_f2){ fnf(a[0], b[0]), fnf(a[1], b[1]) };                       \
}                                                                               \
kido_f4 _simd_##name##_f4(kido_f4 a, kido_f4 b) {                               \
    return (kido_f4){                                                           \
        fnf(a[0], b[0]), fnf(a[1], b[1]), fnf(a[2], b[2]), fnf(a[3], b[3])      \
    };                                                                          \
}                                                                               \
kido_f8 _simd_##name##_f8(kido_f8 a, kido_f8 b) {                               \
    return (kido_f8){                                                           \
        fnf(a[0], b[0]), fnf(a[1], b[1]), fnf(a[2], b[2]), fnf(a[3], b[3]),     \
        fnf(a[4], b[4]), fnf(a[5], b[5]), fnf(a[6], b[6]), fnf(a[7], b[7])      \
    };                                                                          \
}                                                                               \
kido_f16 _simd_##name##_f16(kido_f16 a, kido_f16 b) {                           \
    return (kido_f16){                                                          \
        fnf(a[0],  b[0]),  fnf(a[1],  b[1]),  fnf(a[2],  b[2]),  fnf(a[3],  b[3]),  \
        fnf(a[4],  b[4]),  fnf(a[5],  b[5]),  fnf(a[6],  b[6]),  fnf(a[7],  b[7]),  \
        fnf(a[8],  b[8]),  fnf(a[9],  b[9]),  fnf(a[10], b[10]), fnf(a[11], b[11]), \
        fnf(a[12], b[12]), fnf(a[13], b[13]), fnf(a[14], b[14]), fnf(a[15], b[15])  \
    };                                                                          \
}                                                                               \
kido_d2 _simd_##name##_d2(kido_d2 a, kido_d2 b) {                               \
    return (kido_d2){ fnd(a[0], b[0]), fnd(a[1], b[1]) };                       \
}                                                                               \
kido_d4 _simd_##name##_d4(kido_d4 a, kido_d4 b) {                               \
    return (kido_d4){                                                           \
        fnd(a[0], b[0]), fnd(a[1], b[1]), fnd(a[2], b[2]), fnd(a[3], b[3])      \
    };                                                                          \
}                                                                               \
kido_d8 _simd_##name##_d8(kido_d8 a, kido_d8 b) {                               \
    return (kido_d8){                                                           \
        fnd(a[0], b[0]), fnd(a[1], b[1]), fnd(a[2], b[2]), fnd(a[3], b[3]),     \
        fnd(a[4], b[4]), fnd(a[5], b[5]), fnd(a[6], b[6]), fnd(a[7], b[7])      \
    };                                                                          \
}

/* Mandatory libmlx.dylib unary set */
KIDO_SIMD_UNARY(acos,  acosf,  acos)
KIDO_SIMD_UNARY(acosh, acoshf, acosh)
KIDO_SIMD_UNARY(asin,  asinf,  asin)
KIDO_SIMD_UNARY(asinh, asinhf, asinh)
KIDO_SIMD_UNARY(atan,  atanf,  atan)
KIDO_SIMD_UNARY(atanh, atanhf, atanh)
KIDO_SIMD_UNARY(cosh,  coshf,  cosh)
KIDO_SIMD_UNARY(expm1, expm1f, expm1)
KIDO_SIMD_UNARY(log,   logf,   log)
KIDO_SIMD_UNARY(log10, log10f, log10)
KIDO_SIMD_UNARY(log1p, log1pf, log1p)
KIDO_SIMD_UNARY(log2,  log2f,  log2)
KIDO_SIMD_UNARY(sinh,  sinhf,  sinh)
KIDO_SIMD_UNARY(tan,   tanf,   tan)
KIDO_SIMD_UNARY(tanh,  tanhf,  tanh)

/* Standard <simd/math.h> unary siblings */
KIDO_SIMD_UNARY(cbrt,  cbrtf,  cbrt)
KIDO_SIMD_UNARY(ceil,  ceilf,  ceil)
KIDO_SIMD_UNARY(cos,   cosf,   cos)
KIDO_SIMD_UNARY(erf,   erff,   erf)
KIDO_SIMD_UNARY(erfc,  erfcf,  erfc)
KIDO_SIMD_UNARY(exp,   expf,   exp)
KIDO_SIMD_UNARY(exp10, kido_exp10f, kido_exp10)
KIDO_SIMD_UNARY(exp2,  exp2f,  exp2)
KIDO_SIMD_UNARY(floor, floorf, floor)
KIDO_SIMD_UNARY(lgamma, lgammaf, lgamma)
KIDO_SIMD_UNARY(rint,  rintf,  rint)
KIDO_SIMD_UNARY(round, roundf, round)
KIDO_SIMD_UNARY(sin,   sinf,   sin)
KIDO_SIMD_UNARY(tgamma, tgammaf, tgamma)
KIDO_SIMD_UNARY(trunc, truncf, trunc)

/* Mandatory libmlx.dylib binary set */
KIDO_SIMD_BINARY(atan2,     atan2f,     atan2)
KIDO_SIMD_BINARY(pow,       powf,       pow)
KIDO_SIMD_BINARY(remainder, remainderf, remainder)

/* Standard <simd/math.h> binary siblings */
KIDO_SIMD_BINARY(fmod,      fmodf,      fmod)
KIDO_SIMD_BINARY(hypot,     hypotf,     hypot)
KIDO_SIMD_BINARY(nextafter, nextafterf, nextafter)

/* Fused multiply-add */
kido_f2
_simd_fma_f2(kido_f2 a, kido_f2 b, kido_f2 c)
{
    return (kido_f2){ fmaf(a[0], b[0], c[0]), fmaf(a[1], b[1], c[1]) };
}

kido_f4
_simd_fma_f4(kido_f4 a, kido_f4 b, kido_f4 c)
{
    return (kido_f4){
        fmaf(a[0], b[0], c[0]), fmaf(a[1], b[1], c[1]),
        fmaf(a[2], b[2], c[2]), fmaf(a[3], b[3], c[3])
    };
}

kido_d2
_simd_fma_d2(kido_d2 a, kido_d2 b, kido_d2 c)
{
    return (kido_d2){ fma(a[0], b[0], c[0]), fma(a[1], b[1], c[1]) };
}

kido_d4
_simd_fma_d4(kido_d4 a, kido_d4 b, kido_d4 c)
{
    return (kido_d4){
        fma(a[0], b[0], c[0]), fma(a[1], b[1], c[1]),
        fma(a[2], b[2], c[2]), fma(a[3], b[3], c[3])
    };
}

/* Simultaneous sine/cosine matching Apple's <simd/math.h> ABI */
void
_simd_sincos_f2(kido_f2 x, kido_f2 *sinp, kido_f2 *cosp)
{
    float s0, c0, s1, c1;
    sincosf(x[0], &s0, &c0);
    sincosf(x[1], &s1, &c1);
    *sinp = (kido_f2){ s0, s1 };
    *cosp = (kido_f2){ c0, c1 };
}

void
_simd_sincos_f4(kido_f4 x, kido_f4 *sinp, kido_f4 *cosp)
{
    float s0, c0, s1, c1, s2, c2, s3, c3;
    sincosf(x[0], &s0, &c0);
    sincosf(x[1], &s1, &c1);
    sincosf(x[2], &s2, &c2);
    sincosf(x[3], &s3, &c3);
    *sinp = (kido_f4){ s0, s1, s2, s3 };
    *cosp = (kido_f4){ c0, c1, c2, c3 };
}

void
_simd_sincos_d2(kido_d2 x, kido_d2 *sinp, kido_d2 *cosp)
{
    double s0, c0, s1, c1;
    sincos(x[0], &s0, &c0);
    sincos(x[1], &s1, &c1);
    *sinp = (kido_d2){ s0, s1 };
    *cosp = (kido_d2){ c0, c1 };
}

void
_simd_sincos_d4(kido_d4 x, kido_d4 *sinp, kido_d4 *cosp)
{
    double s0, c0, s1, c1, s2, c2, s3, c3;
    sincos(x[0], &s0, &c0);
    sincos(x[1], &s1, &c1);
    sincos(x[2], &s2, &c2);
    sincos(x[3], &s3, &c3);
    *sinp = (kido_d4){ s0, s1, s2, s3 };
    *cosp = (kido_d4){ c0, c1, c2, c3 };
}

/* SPDX-License-Identifier: Apache-2.0
 * Copyright (c) 2026 The kido authors
 *
 * Clean-room Fortran-to-C runtime support, IEEE-754 machine constants, and
 * f2c-to-CBLAS return-value adapters for Netlib CLAPACK 3.2.1 inside
 * KidoDarwin's Accelerate.framework.
 */

#include <ctype.h>
#include <float.h>
#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef int32_t integer;
typedef uint32_t uinteger;
typedef int32_t logical;
typedef int32_t ftnlen;
typedef float real;
typedef double doublereal;
typedef struct { real r, i; } complex;
typedef struct { doublereal r, i; } doublecomplex;

#define KIDO_HIDDEN __attribute__((visibility("hidden")))

/* CBLAS declarations provided by OpenBLAS in the same dylib. */
extern float cblas_sdot(const int n, const float *x, const int incx, const float *y, const int incy);
extern float cblas_sdsdot(const int n, const float alpha, const float *x, const int incx, const float *y, const int incy);
extern float cblas_snrm2(const int n, const float *x, const int incx);
extern float cblas_sasum(const int n, const float *x, const int incx);
extern float cblas_scnrm2(const int n, const void *x, const int incx);
extern float cblas_scasum(const int n, const void *x, const int incx);
extern void cblas_cdotc_sub(const int n, const void *x, const int incx, const void *y, const int incy, void *ret);
extern void cblas_cdotu_sub(const int n, const void *x, const int incx, const void *y, const int incy, void *ret);
extern void cblas_zdotc_sub(const int n, const void *x, const int incx, const void *y, const int incy, void *ret);
extern void cblas_zdotu_sub(const int n, const void *x, const int incx, const void *y, const int incy, void *ret);

/* -------------------------------------------------------------------------
 * f2c-ABI to CBLAS return-value adapters (internal to CLAPACK)
 *
 * CLAPACK 3.2.1 expects f2c calling conventions where REAL functions return
 * double (doublereal) and COMPLEX/DOUBLE COMPLEX functions write their result
 * through a hidden first pointer argument, whereas OpenBLAS exports standard
 * gfortran/Apple C ABI for sdot_/snrm2_/cdotc_/zdotc_.
 * ------------------------------------------------------------------------- */

KIDO_HIDDEN doublereal kido_f2c_sdot_(const integer *n, const real *x, const integer *incx,
                                      const real *y, const integer *incy) {
    if (*n <= 0) return 0.0;
    return (doublereal)cblas_sdot(*n, x, *incx, y, *incy);
}

KIDO_HIDDEN doublereal kido_f2c_sdsdot_(const integer *n, const real *sb,
                                        const real *x, const integer *incx,
                                        const real *y, const integer *incy) {
    return (doublereal)cblas_sdsdot(*n, *sb, x, *incx, y, *incy);
}

KIDO_HIDDEN doublereal kido_f2c_snrm2_(const integer *n, const real *x, const integer *incx) {
    if (*n <= 0 || *incx <= 0) return 0.0;
    return (doublereal)cblas_snrm2(*n, x, *incx);
}

KIDO_HIDDEN doublereal kido_f2c_sasum_(const integer *n, const real *x, const integer *incx) {
    if (*n <= 0 || *incx <= 0) return 0.0;
    return (doublereal)cblas_sasum(*n, x, *incx);
}

KIDO_HIDDEN doublereal kido_f2c_scnrm2_(const integer *n, const complex *x, const integer *incx) {
    if (*n <= 0 || *incx <= 0) return 0.0;
    return (doublereal)cblas_scnrm2(*n, x, *incx);
}

KIDO_HIDDEN doublereal kido_f2c_scasum_(const integer *n, const complex *x, const integer *incx) {
    if (*n <= 0 || *incx <= 0) return 0.0;
    return (doublereal)cblas_scasum(*n, x, *incx);
}

KIDO_HIDDEN void kido_f2c_cdotc_(complex *ret, const integer *n,
                                 const complex *x, const integer *incx,
                                 const complex *y, const integer *incy) {
    if (*n <= 0) {
        ret->r = 0.0f;
        ret->i = 0.0f;
        return;
    }
    cblas_cdotc_sub(*n, x, *incx, y, *incy, ret);
}

KIDO_HIDDEN void kido_f2c_cdotu_(complex *ret, const integer *n,
                                 const complex *x, const integer *incx,
                                 const complex *y, const integer *incy) {
    if (*n <= 0) {
        ret->r = 0.0f;
        ret->i = 0.0f;
        return;
    }
    cblas_cdotu_sub(*n, x, *incx, y, *incy, ret);
}

KIDO_HIDDEN void kido_f2c_zdotc_(doublecomplex *ret, const integer *n,
                                 const doublecomplex *x, const integer *incx,
                                 const doublecomplex *y, const integer *incy) {
    if (*n <= 0) {
        ret->r = 0.0;
        ret->i = 0.0;
        return;
    }
    cblas_zdotc_sub(*n, x, *incx, y, *incy, ret);
}

KIDO_HIDDEN void kido_f2c_zdotu_(doublecomplex *ret, const integer *n,
                                 const doublecomplex *x, const integer *incx,
                                 const doublecomplex *y, const integer *incy) {
    if (*n <= 0) {
        ret->r = 0.0;
        ret->i = 0.0;
        return;
    }
    cblas_zdotu_sub(*n, x, *incx, y, *incy, ret);
}

/* -------------------------------------------------------------------------
 * Core LAPACK auxiliary routines: lsame_, xerbla_, slamch_, dlamch_, timers
 * ------------------------------------------------------------------------- */

logical lsame_(const char *ca, const char *cb) {
    if (!ca || !cb) return 0;
    return (toupper((unsigned char)*ca) == toupper((unsigned char)*cb)) ? 1 : 0;
}

int xerbla_(const char *srname, const integer *info) {
    (void)srname;
    (void)info;
    return 0;
}

int xerbla_array_(const char *srname_array, const integer *srname_len, const integer *info) {
    (void)srname_array;
    (void)srname_len;
    (void)info;
    return 0;
}

static float slamch_impl(const char *cmach) {
    if (!cmach) return 0.0f;
    const float eps = FLT_EPSILON * 0.5f;
    const float rmin = FLT_MIN;
    const float rmax = FLT_MAX;
    switch (toupper((unsigned char)*cmach)) {
    case 'E': return eps;
    case 'S': {
        float sfmin = rmin;
        float small = 1.0f / rmax;
        if (small >= sfmin) sfmin = small * (1.0f + eps);
        return sfmin;
    }
    case 'B': return (float)FLT_RADIX;
    case 'P': return eps * (float)FLT_RADIX;
    case 'N': return (float)FLT_MANT_DIG;
    case 'R': return 1.0f;
    case 'M': return (float)FLT_MIN_EXP;
    case 'U': return rmin;
    case 'L': return (float)FLT_MAX_EXP;
    case 'O': return rmax;
    default:  return 0.0f;
    }
}

/* CLAPACK internally declares slamch_ returning doublereal (f2c convention). */
doublereal slamch_(const char *cmach) {
    return (doublereal)slamch_impl(cmach);
}

/* Apple $NEWLAPACK declares slamch returning float. */
float kido_newlapack_slamch(const char *cmach) __asm__("_slamch$NEWLAPACK");
float kido_newlapack_slamch(const char *cmach) {
    return slamch_impl(cmach);
}

doublereal dlamch_(const char *cmach) {
    if (!cmach) return 0.0;
    const double eps = DBL_EPSILON * 0.5;
    const double rmin = DBL_MIN;
    const double rmax = DBL_MAX;
    switch (toupper((unsigned char)*cmach)) {
    case 'E': return eps;
    case 'S': {
        double sfmin = rmin;
        double small = 1.0 / rmax;
        if (small >= sfmin) sfmin = small * (1.0 + eps);
        return sfmin;
    }
    case 'B': return (double)FLT_RADIX;
    case 'P': return eps * (double)FLT_RADIX;
    case 'N': return (double)DBL_MANT_DIG;
    case 'R': return 1.0;
    case 'M': return (double)DBL_MIN_EXP;
    case 'U': return rmin;
    case 'L': return (double)DBL_MAX_EXP;
    case 'O': return rmax;
    default:  return 0.0;
    }
}

doublereal kido_newlapack_dlamch(const char *cmach) __asm__("_dlamch$NEWLAPACK");
doublereal kido_newlapack_dlamch(const char *cmach) {
    return dlamch_(cmach);
}

doublereal dlamc3_(const doublereal *a, const doublereal *b) {
    volatile doublereal sum = *a + *b;
    return sum;
}

doublereal slamc3_(const real *a, const real *b) {
    volatile real sum = *a + *b;
    return (doublereal)sum;
}

doublereal dsecnd_(void) {
    struct timespec ts;
    if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0) return 0.0;
    return (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
}

doublereal second_(void) {
    return dsecnd_();
}

/* -------------------------------------------------------------------------
 * f2c intrinsic math and character helpers (hidden internal symbols)
 * ------------------------------------------------------------------------- */

KIDO_HIDDEN doublereal r_sign(const real *a, const real *b) {
    double x = (*a >= 0.0f) ? (double)(*a) : -(double)(*a);
    return (*b >= 0.0f) ? x : -x;
}

KIDO_HIDDEN doublereal d_sign(const doublereal *a, const doublereal *b) {
    double x = (*a >= 0.0) ? *a : -*a;
    return (*b >= 0.0) ? x : -x;
}

KIDO_HIDDEN doublereal r_lg10(const real *x) {
    return log10((double)(*x));
}

KIDO_HIDDEN doublereal d_lg10(const doublereal *x) {
    return log10(*x);
}

KIDO_HIDDEN doublereal r_imag(const complex *z) {
    return (doublereal)z->i;
}

KIDO_HIDDEN doublereal d_imag(const doublecomplex *z) {
    return z->i;
}

KIDO_HIDDEN void r_cnjg(complex *r, const complex *z) {
    r->r = z->r;
    r->i = -z->i;
}

KIDO_HIDDEN void d_cnjg(doublecomplex *r, const doublecomplex *z) {
    r->r = z->r;
    r->i = -z->i;
}

KIDO_HIDDEN doublereal kido_f2c_c_abs(const complex *z) {
    return hypot((double)z->r, (double)z->i);
}

KIDO_HIDDEN doublereal kido_f2c_z_abs(const doublecomplex *z) {
    return hypot(z->r, z->i);
}

KIDO_HIDDEN void c_div(complex *c, const complex *a, const complex *b) {
    double ar = a->r, ai = a->i;
    double br = b->r, bi = b->i;
    double ratio, den;
    if (fabs(br) >= fabs(bi)) {
        ratio = bi / br;
        den = br + bi * ratio;
        c->r = (float)((ar + ai * ratio) / den);
        c->i = (float)((ai - ar * ratio) / den);
    } else {
        ratio = br / bi;
        den = bi + br * ratio;
        c->r = (float)((ar * ratio + ai) / den);
        c->i = (float)((ai * ratio - ar) / den);
    }
}

KIDO_HIDDEN void z_div(doublecomplex *c, const doublecomplex *a, const doublecomplex *b) {
    double ar = a->r, ai = a->i;
    double br = b->r, bi = b->i;
    double ratio, den;
    if (fabs(br) >= fabs(bi)) {
        ratio = bi / br;
        den = br + bi * ratio;
        c->r = (ar + ai * ratio) / den;
        c->i = (ai - ar * ratio) / den;
    } else {
        ratio = br / bi;
        den = bi + br * ratio;
        c->r = (ar * ratio + ai) / den;
        c->i = (ai * ratio - ar) / den;
    }
}

KIDO_HIDDEN void c_sqrt(complex *r, const complex *z) {
    double zr = z->r, zi = z->i;
    double mag = hypot(zr, zi);
    if (mag == 0.0) {
        r->r = 0.0f;
        r->i = 0.0f;
    } else if (zr > 0.0) {
        double t = sqrt(0.5 * (mag + zr));
        r->r = (float)t;
        r->i = (float)(0.5 * zi / t);
    } else {
        double t = sqrt(0.5 * (mag - zr));
        if (zi < 0.0) t = -t;
        r->r = (float)(0.5 * zi / t);
        r->i = (float)t;
    }
}

KIDO_HIDDEN void z_sqrt(doublecomplex *r, const doublecomplex *z) {
    double zr = z->r, zi = z->i;
    double mag = hypot(zr, zi);
    if (mag == 0.0) {
        r->r = 0.0;
        r->i = 0.0;
    } else if (zr > 0.0) {
        double t = sqrt(0.5 * (mag + zr));
        r->r = t;
        r->i = 0.5 * zi / t;
    } else {
        double t = sqrt(0.5 * (mag - zr));
        if (zi < 0.0) t = -t;
        r->r = 0.5 * zi / t;
        r->i = t;
    }
}

KIDO_HIDDEN void c_exp(complex *r, const complex *z) {
    double ex = exp((double)z->r);
    r->r = (float)(ex * cos((double)z->i));
    r->i = (float)(ex * sin((double)z->i));
}

KIDO_HIDDEN void z_exp(doublecomplex *r, const doublecomplex *z) {
    double ex = exp(z->r);
    r->r = ex * cos(z->i);
    r->i = ex * sin(z->i);
}

KIDO_HIDDEN integer i_nint(const real *x) {
    double v = (double)(*x);
    return (v >= 0.0) ? (integer)floor(v + 0.5) : -(integer)floor(0.5 - v);
}

KIDO_HIDDEN integer i_dnnt(const doublereal *x) {
    double v = *x;
    return (v >= 0.0) ? (integer)floor(v + 0.5) : -(integer)floor(0.5 - v);
}

KIDO_HIDDEN integer i_len(const char *s, ftnlen n) {
    (void)s;
    return (integer)n;
}

KIDO_HIDDEN integer pow_ii(const integer *ap, const integer *bp) {
    integer x = *ap;
    integer n = *bp;
    integer pow_val = 1;
    if (n <= 0) {
        if (n == 0 || x == 1) return 1;
        if (x != -1) return (x == 0) ? 1 : 0;
        return (n & 1) ? -1 : 1;
    }
    uint32_t u = (uint32_t)n;
    for (;;) {
        if (u & 1u) pow_val *= x;
        u >>= 1;
        if (!u) break;
        x *= x;
    }
    return pow_val;
}

KIDO_HIDDEN doublereal pow_di(const doublereal *ap, const integer *bp) {
    double x = *ap;
    int64_t n = *bp;
    double pow_val = 1.0;
    if (n != 0) {
        uint64_t u;
        if (n < 0) {
            u = (uint64_t)(-n);
            x = 1.0 / x;
        } else {
            u = (uint64_t)n;
        }
        for (;;) {
            if (u & 1u) pow_val *= x;
            u >>= 1;
            if (!u) break;
            x *= x;
        }
    }
    return pow_val;
}

KIDO_HIDDEN doublereal pow_ri(const real *ap, const integer *bp) {
    double x = (double)(*ap);
    return pow_di(&x, bp);
}

KIDO_HIDDEN doublereal pow_dd(const doublereal *ap, const doublereal *bp) {
    return pow(*ap, *bp);
}

KIDO_HIDDEN void pow_zi(doublecomplex *p, const doublecomplex *a, const integer *b) {
    int64_t n = *b;
    doublecomplex x = *a;
    doublecomplex q = {1.0, 0.0};
    doublecomplex one = {1.0, 0.0};
    if (n != 0) {
        uint64_t u;
        if (n < 0) {
            u = (uint64_t)(-n);
            z_div(&x, &one, &x);
        } else {
            u = (uint64_t)n;
        }
        for (;;) {
            if (u & 1u) {
                double tr = q.r * x.r - q.i * x.i;
                double ti = q.r * x.i + q.i * x.r;
                q.r = tr;
                q.i = ti;
            }
            u >>= 1;
            if (!u) break;
            double tr = x.r * x.r - x.i * x.i;
            double ti = 2.0 * x.r * x.i;
            x.r = tr;
            x.i = ti;
        }
    }
    *p = q;
}

KIDO_HIDDEN void pow_ci(complex *p, const complex *a, const integer *b) {
    doublecomplex da = {(double)a->r, (double)a->i};
    doublecomplex dp;
    pow_zi(&dp, &da, b);
    p->r = (float)dp.r;
    p->i = (float)dp.i;
}

KIDO_HIDDEN integer s_cmp(const char *a, const char *b, ftnlen la, ftnlen lb) {
    const unsigned char *ua = (const unsigned char *)a;
    const unsigned char *ub = (const unsigned char *)b;
    ftnlen n = (la < lb) ? la : lb;
    for (ftnlen i = 0; i < n; ++i) {
        if (ua[i] != ub[i]) return (ua[i] < ub[i]) ? -1 : 1;
    }
    for (ftnlen i = n; i < la; ++i) {
        if (ua[i] != ' ') return (ua[i] < ' ') ? -1 : 1;
    }
    for (ftnlen i = n; i < lb; ++i) {
        if (ub[i] != ' ') return (' ' < ub[i]) ? -1 : 1;
    }
    return 0;
}

KIDO_HIDDEN void s_copy(char *a, const char *b, ftnlen la, ftnlen lb) {
    if (la <= 0) return;
    ftnlen copy_len = (lb < la) ? lb : la;
    if (copy_len > 0) {
        memmove(a, b, (size_t)copy_len);
    }
    if (la > copy_len) {
        memset(a + copy_len, ' ', (size_t)(la - copy_len));
    }
}

KIDO_HIDDEN void s_cat(char *lp, char *rpp[], const ftnlen rnp[], const integer *np, ftnlen ll) {
    if (ll <= 0) return;
    char stack_buf[256];
    char *tmp = ((size_t)ll <= sizeof(stack_buf)) ? stack_buf : (char *)malloc((size_t)ll);
    if (!tmp) return;

    ftnlen pos = 0;
    integer count = *np;
    for (integer i = 0; i < count && pos < ll; ++i) {
        ftnlen seg_len = rnp[i];
        if (seg_len <= 0) continue;
        ftnlen take = (ll - pos < seg_len) ? (ll - pos) : seg_len;
        memcpy(tmp + pos, rpp[i], (size_t)take);
        pos += take;
    }
    if (pos < ll) {
        memset(tmp + pos, ' ', (size_t)(ll - pos));
    }
    memcpy(lp, tmp, (size_t)ll);
    if (tmp != stack_buf) free(tmp);
}

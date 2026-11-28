/* SPDX-License-Identifier: Apache-2.0
 * Copyright (c) 2026 The kido authors
 *
 * Clean-room LAPACK / CLAPACK header supporting both classic Fortran-ABI
 * symbols and Apple ACCELERATE_NEW_LAPACK ($NEWLAPACK) aliases.
 */

#ifndef _KIDO_CLAPACK_H_
#define _KIDO_CLAPACK_H_

#include <Accelerate/cblas.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef __LAPACK_int __CLPK_integer;
typedef __LAPACK_bool __CLPK_logical;
typedef float __CLPK_real;
typedef double __CLPK_doublereal;
typedef __LAPACK_float_complex __CLPK_complex;
typedef __LAPACK_double_complex __CLPK_doublecomplex;

/* LU factorization, solve, and inverse */
void sgetrf_(const __LAPACK_int *m, const __LAPACK_int *n, float *a, const __LAPACK_int *lda, __LAPACK_int *ipiv, __LAPACK_int *info) __LAPACK_ALIAS(sgetrf);
void dgetrf_(const __LAPACK_int *m, const __LAPACK_int *n, double *a, const __LAPACK_int *lda, __LAPACK_int *ipiv, __LAPACK_int *info) __LAPACK_ALIAS(dgetrf);
void cgetrf_(const __LAPACK_int *m, const __LAPACK_int *n, __LAPACK_float_complex *a, const __LAPACK_int *lda, __LAPACK_int *ipiv, __LAPACK_int *info) __LAPACK_ALIAS(cgetrf);
void zgetrf_(const __LAPACK_int *m, const __LAPACK_int *n, __LAPACK_double_complex *a, const __LAPACK_int *lda, __LAPACK_int *ipiv, __LAPACK_int *info) __LAPACK_ALIAS(zgetrf);

void sgetri_(const __LAPACK_int *n, float *a, const __LAPACK_int *lda, const __LAPACK_int *ipiv, float *work, const __LAPACK_int *lwork, __LAPACK_int *info) __LAPACK_ALIAS(sgetri);
void dgetri_(const __LAPACK_int *n, double *a, const __LAPACK_int *lda, const __LAPACK_int *ipiv, double *work, const __LAPACK_int *lwork, __LAPACK_int *info) __LAPACK_ALIAS(dgetri);
void cgetri_(const __LAPACK_int *n, __LAPACK_float_complex *a, const __LAPACK_int *lda, const __LAPACK_int *ipiv, __LAPACK_float_complex *work, const __LAPACK_int *lwork, __LAPACK_int *info) __LAPACK_ALIAS(cgetri);
void zgetri_(const __LAPACK_int *n, __LAPACK_double_complex *a, const __LAPACK_int *lda, const __LAPACK_int *ipiv, __LAPACK_double_complex *work, const __LAPACK_int *lwork, __LAPACK_int *info) __LAPACK_ALIAS(zgetri);

void sgetrs_(const char *trans, const __LAPACK_int *n, const __LAPACK_int *nrhs, const float *a, const __LAPACK_int *lda, const __LAPACK_int *ipiv, float *b, const __LAPACK_int *ldb, __LAPACK_int *info) __LAPACK_ALIAS(sgetrs);
void dgetrs_(const char *trans, const __LAPACK_int *n, const __LAPACK_int *nrhs, const double *a, const __LAPACK_int *lda, const __LAPACK_int *ipiv, double *b, const __LAPACK_int *ldb, __LAPACK_int *info) __LAPACK_ALIAS(dgetrs);
void cgetrs_(const char *trans, const __LAPACK_int *n, const __LAPACK_int *nrhs, const __LAPACK_float_complex *a, const __LAPACK_int *lda, const __LAPACK_int *ipiv, __LAPACK_float_complex *b, const __LAPACK_int *ldb, __LAPACK_int *info) __LAPACK_ALIAS(cgetrs);
void zgetrs_(const char *trans, const __LAPACK_int *n, const __LAPACK_int *nrhs, const __LAPACK_double_complex *a, const __LAPACK_int *lda, const __LAPACK_int *ipiv, __LAPACK_double_complex *b, const __LAPACK_int *ldb, __LAPACK_int *info) __LAPACK_ALIAS(zgetrs);

void sgesv_(const __LAPACK_int *n, const __LAPACK_int *nrhs, float *a, const __LAPACK_int *lda, __LAPACK_int *ipiv, float *b, const __LAPACK_int *ldb, __LAPACK_int *info) __LAPACK_ALIAS(sgesv);
void dgesv_(const __LAPACK_int *n, const __LAPACK_int *nrhs, double *a, const __LAPACK_int *lda, __LAPACK_int *ipiv, double *b, const __LAPACK_int *ldb, __LAPACK_int *info) __LAPACK_ALIAS(dgesv);
void cgesv_(const __LAPACK_int *n, const __LAPACK_int *nrhs, __LAPACK_float_complex *a, const __LAPACK_int *lda, __LAPACK_int *ipiv, __LAPACK_float_complex *b, const __LAPACK_int *ldb, __LAPACK_int *info) __LAPACK_ALIAS(cgesv);
void zgesv_(const __LAPACK_int *n, const __LAPACK_int *nrhs, __LAPACK_double_complex *a, const __LAPACK_int *lda, __LAPACK_int *ipiv, __LAPACK_double_complex *b, const __LAPACK_int *ldb, __LAPACK_int *info) __LAPACK_ALIAS(zgesv);

/* Cholesky and triangular inverse */
void spotrf_(const char *uplo, const __LAPACK_int *n, float *a, const __LAPACK_int *lda, __LAPACK_int *info) __LAPACK_ALIAS(spotrf);
void dpotrf_(const char *uplo, const __LAPACK_int *n, double *a, const __LAPACK_int *lda, __LAPACK_int *info) __LAPACK_ALIAS(dpotrf);
void cpotrf_(const char *uplo, const __LAPACK_int *n, __LAPACK_float_complex *a, const __LAPACK_int *lda, __LAPACK_int *info) __LAPACK_ALIAS(cpotrf);
void zpotrf_(const char *uplo, const __LAPACK_int *n, __LAPACK_double_complex *a, const __LAPACK_int *lda, __LAPACK_int *info) __LAPACK_ALIAS(zpotrf);

void spotri_(const char *uplo, const __LAPACK_int *n, float *a, const __LAPACK_int *lda, __LAPACK_int *info) __LAPACK_ALIAS(spotri);
void dpotri_(const char *uplo, const __LAPACK_int *n, double *a, const __LAPACK_int *lda, __LAPACK_int *info) __LAPACK_ALIAS(dpotri);
void spotrs_(const char *uplo, const __LAPACK_int *n, const __LAPACK_int *nrhs, const float *a, const __LAPACK_int *lda, float *b, const __LAPACK_int *ldb, __LAPACK_int *info) __LAPACK_ALIAS(spotrs);
void dpotrs_(const char *uplo, const __LAPACK_int *n, const __LAPACK_int *nrhs, const double *a, const __LAPACK_int *lda, double *b, const __LAPACK_int *ldb, __LAPACK_int *info) __LAPACK_ALIAS(dpotrs);

void strtri_(const char *uplo, const char *diag, const __LAPACK_int *n, float *a, const __LAPACK_int *lda, __LAPACK_int *info) __LAPACK_ALIAS(strtri);
void dtrtri_(const char *uplo, const char *diag, const __LAPACK_int *n, double *a, const __LAPACK_int *lda, __LAPACK_int *info) __LAPACK_ALIAS(dtrtri);
void ctrtri_(const char *uplo, const char *diag, const __LAPACK_int *n, __LAPACK_float_complex *a, const __LAPACK_int *lda, __LAPACK_int *info) __LAPACK_ALIAS(ctrtri);
void ztrtri_(const char *uplo, const char *diag, const __LAPACK_int *n, __LAPACK_double_complex *a, const __LAPACK_int *lda, __LAPACK_int *info) __LAPACK_ALIAS(ztrtri);

/* QR factorization */
void sgeqrf_(const __LAPACK_int *m, const __LAPACK_int *n, float *a, const __LAPACK_int *lda, float *tau, float *work, const __LAPACK_int *lwork, __LAPACK_int *info) __LAPACK_ALIAS(sgeqrf);
void dgeqrf_(const __LAPACK_int *m, const __LAPACK_int *n, double *a, const __LAPACK_int *lda, double *tau, double *work, const __LAPACK_int *lwork, __LAPACK_int *info) __LAPACK_ALIAS(dgeqrf);
void cgeqrf_(const __LAPACK_int *m, const __LAPACK_int *n, __LAPACK_float_complex *a, const __LAPACK_int *lda, __LAPACK_float_complex *tau, __LAPACK_float_complex *work, const __LAPACK_int *lwork, __LAPACK_int *info) __LAPACK_ALIAS(cgeqrf);
void zgeqrf_(const __LAPACK_int *m, const __LAPACK_int *n, __LAPACK_double_complex *a, const __LAPACK_int *lda, __LAPACK_double_complex *tau, __LAPACK_double_complex *work, const __LAPACK_int *lwork, __LAPACK_int *info) __LAPACK_ALIAS(zgeqrf);

void sorgqr_(const __LAPACK_int *m, const __LAPACK_int *n, const __LAPACK_int *k, float *a, const __LAPACK_int *lda, const float *tau, float *work, const __LAPACK_int *lwork, __LAPACK_int *info) __LAPACK_ALIAS(sorgqr);
void dorgqr_(const __LAPACK_int *m, const __LAPACK_int *n, const __LAPACK_int *k, double *a, const __LAPACK_int *lda, const double *tau, double *work, const __LAPACK_int *lwork, __LAPACK_int *info) __LAPACK_ALIAS(dorgqr);
void cungqr_(const __LAPACK_int *m, const __LAPACK_int *n, const __LAPACK_int *k, __LAPACK_float_complex *a, const __LAPACK_int *lda, const __LAPACK_float_complex *tau, __LAPACK_float_complex *work, const __LAPACK_int *lwork, __LAPACK_int *info) __LAPACK_ALIAS(cungqr);
void zungqr_(const __LAPACK_int *m, const __LAPACK_int *n, const __LAPACK_int *k, __LAPACK_double_complex *a, const __LAPACK_int *lda, const __LAPACK_double_complex *tau, __LAPACK_double_complex *work, const __LAPACK_int *lwork, __LAPACK_int *info) __LAPACK_ALIAS(zungqr);

/* Symmetric / Hermitian and general eigensolvers */
void ssyevd_(const char *jobz, const char *uplo, const __LAPACK_int *n, float *a, const __LAPACK_int *lda, float *w, float *work, const __LAPACK_int *lwork, __LAPACK_int *iwork, const __LAPACK_int *liwork, __LAPACK_int *info) __LAPACK_ALIAS(ssyevd);
void dsyevd_(const char *jobz, const char *uplo, const __LAPACK_int *n, double *a, const __LAPACK_int *lda, double *w, double *work, const __LAPACK_int *lwork, __LAPACK_int *iwork, const __LAPACK_int *liwork, __LAPACK_int *info) __LAPACK_ALIAS(dsyevd);
void cheevd_(const char *jobz, const char *uplo, const __LAPACK_int *n, __LAPACK_float_complex *a, const __LAPACK_int *lda, float *w, __LAPACK_float_complex *work, const __LAPACK_int *lwork, float *rwork, const __LAPACK_int *lrwork, __LAPACK_int *iwork, const __LAPACK_int *liwork, __LAPACK_int *info) __LAPACK_ALIAS(cheevd);
void zheevd_(const char *jobz, const char *uplo, const __LAPACK_int *n, __LAPACK_double_complex *a, const __LAPACK_int *lda, double *w, __LAPACK_double_complex *work, const __LAPACK_int *lwork, double *rwork, const __LAPACK_int *lrwork, __LAPACK_int *iwork, const __LAPACK_int *liwork, __LAPACK_int *info) __LAPACK_ALIAS(zheevd);

void sgeev_(const char *jobvl, const char *jobvr, const __LAPACK_int *n, float *a, const __LAPACK_int *lda, float *wr, float *wi, float *vl, const __LAPACK_int *ldvl, float *vr, const __LAPACK_int *ldvr, float *work, const __LAPACK_int *lwork, __LAPACK_int *info) __LAPACK_ALIAS(sgeev);
void dgeev_(const char *jobvl, const char *jobvr, const __LAPACK_int *n, double *a, const __LAPACK_int *lda, double *wr, double *wi, double *vl, const __LAPACK_int *ldvl, double *vr, const __LAPACK_int *ldvr, double *work, const __LAPACK_int *lwork, __LAPACK_int *info) __LAPACK_ALIAS(dgeev);
void cgeev_(const char *jobvl, const char *jobvr, const __LAPACK_int *n, __LAPACK_float_complex *a, const __LAPACK_int *lda, __LAPACK_float_complex *w, __LAPACK_float_complex *vl, const __LAPACK_int *ldvl, __LAPACK_float_complex *vr, const __LAPACK_int *ldvr, __LAPACK_float_complex *work, const __LAPACK_int *lwork, float *rwork, __LAPACK_int *info) __LAPACK_ALIAS(cgeev);
void zgeev_(const char *jobvl, const char *jobvr, const __LAPACK_int *n, __LAPACK_double_complex *a, const __LAPACK_int *lda, __LAPACK_double_complex *w, __LAPACK_double_complex *vl, const __LAPACK_int *ldvl, __LAPACK_double_complex *vr, const __LAPACK_int *ldvr, __LAPACK_double_complex *work, const __LAPACK_int *lwork, double *rwork, __LAPACK_int *info) __LAPACK_ALIAS(zgeev);

/* Singular value decomposition */
void sgesdd_(const char *jobz, const __LAPACK_int *m, const __LAPACK_int *n, float *a, const __LAPACK_int *lda, float *s, float *u, const __LAPACK_int *ldu, float *vt, const __LAPACK_int *ldvt, float *work, const __LAPACK_int *lwork, __LAPACK_int *iwork, __LAPACK_int *info) __LAPACK_ALIAS(sgesdd);
void dgesdd_(const char *jobz, const __LAPACK_int *m, const __LAPACK_int *n, double *a, const __LAPACK_int *lda, double *s, double *u, const __LAPACK_int *ldu, double *vt, const __LAPACK_int *ldvt, double *work, const __LAPACK_int *lwork, __LAPACK_int *iwork, __LAPACK_int *info) __LAPACK_ALIAS(dgesdd);
void cgesdd_(const char *jobz, const __LAPACK_int *m, const __LAPACK_int *n, __LAPACK_float_complex *a, const __LAPACK_int *lda, float *s, __LAPACK_float_complex *u, const __LAPACK_int *ldu, __LAPACK_float_complex *vt, const __LAPACK_int *ldvt, __LAPACK_float_complex *work, const __LAPACK_int *lwork, float *rwork, __LAPACK_int *iwork, __LAPACK_int *info) __LAPACK_ALIAS(cgesdd);
void zgesdd_(const char *jobz, const __LAPACK_int *m, const __LAPACK_int *n, __LAPACK_double_complex *a, const __LAPACK_int *lda, double *s, __LAPACK_double_complex *u, const __LAPACK_int *ldu, __LAPACK_double_complex *vt, const __LAPACK_int *ldvt, __LAPACK_double_complex *work, const __LAPACK_int *lwork, double *rwork, __LAPACK_int *iwork, __LAPACK_int *info) __LAPACK_ALIAS(zgesdd);

void sgesvd_(const char *jobu, const char *jobvt, const __LAPACK_int *m, const __LAPACK_int *n, float *a, const __LAPACK_int *lda, float *s, float *u, const __LAPACK_int *ldu, float *vt, const __LAPACK_int *ldvt, float *work, const __LAPACK_int *lwork, __LAPACK_int *info) __LAPACK_ALIAS(sgesvd);
void dgesvd_(const char *jobu, const char *jobvt, const __LAPACK_int *m, const __LAPACK_int *n, double *a, const __LAPACK_int *lda, double *s, double *u, const __LAPACK_int *ldu, double *vt, const __LAPACK_int *ldvt, double *work, const __LAPACK_int *lwork, __LAPACK_int *info) __LAPACK_ALIAS(dgesvd);

/* Least squares */
void sgels_(const char *trans, const __LAPACK_int *m, const __LAPACK_int *n, const __LAPACK_int *nrhs, float *a, const __LAPACK_int *lda, float *b, const __LAPACK_int *ldb, float *work, const __LAPACK_int *lwork, __LAPACK_int *info) __LAPACK_ALIAS(sgels);
void dgels_(const char *trans, const __LAPACK_int *m, const __LAPACK_int *n, const __LAPACK_int *nrhs, double *a, const __LAPACK_int *lda, double *b, const __LAPACK_int *ldb, double *work, const __LAPACK_int *lwork, __LAPACK_int *info) __LAPACK_ALIAS(dgels);

/* Auxiliaries */
double dlamch_(const char *cmach) __LAPACK_ALIAS(dlamch);
#ifdef ACCELERATE_NEW_LAPACK
float slamch_(const char *cmach) __LAPACK_ALIAS(slamch);
#else
double slamch_(const char *cmach);
#endif
__LAPACK_bool lsame_(const char *ca, const char *cb) __LAPACK_ALIAS(lsame);

#ifdef __cplusplus
}
#endif

#endif /* _KIDO_CLAPACK_H_ */

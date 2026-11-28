/* SPDX-License-Identifier: Apache-2.0
 * Copyright (c) 2026 The kido authors
 *
 * Clean-room CBLAS header supporting both classic CBLAS and Apple
 * ACCELERATE_NEW_LAPACK ($NEWLAPACK) symbol aliases.
 */

#ifndef _KIDO_CBLAS_H_
#define _KIDO_CBLAS_H_

#include <stddef.h>

#ifdef __cplusplus
#include <complex>
typedef std::complex<float>  __LAPACK_float_complex;
typedef std::complex<double> __LAPACK_double_complex;
#else
#include <complex.h>
typedef float _Complex  __LAPACK_float_complex;
typedef double _Complex __LAPACK_double_complex;
#endif

#ifndef __LAPACK_INT_DEFINED
#define __LAPACK_INT_DEFINED
typedef int __LAPACK_int;
typedef int __LAPACK_bool;
#endif

#ifndef __KIDO_LAPACK_ALIAS_DEFINED
#define __KIDO_LAPACK_ALIAS_DEFINED
#ifdef ACCELERATE_NEW_LAPACK
#define __KIDO_STR2(x) #x
#define __KIDO_STR(x) __KIDO_STR2(x)
#define __LAPACK_ALIAS(sym) __asm("_" __KIDO_STR(sym) "$NEWLAPACK")
#else
#define __LAPACK_ALIAS(sym)
#endif
#endif

#ifdef __cplusplus
extern "C" {
#endif

#ifndef CBLAS_ENUM_DEFINED_H
#define CBLAS_ENUM_DEFINED_H
enum CBLAS_ORDER { CblasRowMajor = 101, CblasColMajor = 102 };
enum CBLAS_TRANSPOSE { CblasNoTrans = 111, CblasTrans = 112, CblasConjTrans = 113, AtlasConj = 114 };
enum CBLAS_UPLO { CblasUpper = 121, CblasLower = 122 };
enum CBLAS_DIAG { CblasNonUnit = 131, CblasUnit = 132 };
enum CBLAS_SIDE { CblasLeft = 141, CblasRight = 142 };
typedef enum CBLAS_ORDER CBLAS_ORDER;
typedef enum CBLAS_TRANSPOSE CBLAS_TRANSPOSE;
typedef enum CBLAS_UPLO CBLAS_UPLO;
typedef enum CBLAS_DIAG CBLAS_DIAG;
typedef enum CBLAS_SIDE CBLAS_SIDE;
typedef size_t CBLAS_INDEX;
#endif

/* Level 1 BLAS */
float  cblas_sdsdot(const __LAPACK_int N, const float alpha, const float *X, const __LAPACK_int incX, const float *Y, const __LAPACK_int incY) __LAPACK_ALIAS(cblas_sdsdot);
double cblas_dsdot(const __LAPACK_int N, const float *X, const __LAPACK_int incX, const float *Y, const __LAPACK_int incY) __LAPACK_ALIAS(cblas_dsdot);
float  cblas_sdot(const __LAPACK_int N, const float *X, const __LAPACK_int incX, const float *Y, const __LAPACK_int incY) __LAPACK_ALIAS(cblas_sdot);
double cblas_ddot(const __LAPACK_int N, const double *X, const __LAPACK_int incX, const double *Y, const __LAPACK_int incY) __LAPACK_ALIAS(cblas_ddot);
void   cblas_cdotu_sub(const __LAPACK_int N, const void *X, const __LAPACK_int incX, const void *Y, const __LAPACK_int incY, void *dotu) __LAPACK_ALIAS(cblas_cdotu_sub);
void   cblas_cdotc_sub(const __LAPACK_int N, const void *X, const __LAPACK_int incX, const void *Y, const __LAPACK_int incY, void *dotc) __LAPACK_ALIAS(cblas_cdotc_sub);
void   cblas_zdotu_sub(const __LAPACK_int N, const void *X, const __LAPACK_int incX, const void *Y, const __LAPACK_int incY, void *dotu) __LAPACK_ALIAS(cblas_zdotu_sub);
void   cblas_zdotc_sub(const __LAPACK_int N, const void *X, const __LAPACK_int incX, const void *Y, const __LAPACK_int incY, void *dotc) __LAPACK_ALIAS(cblas_zdotc_sub);

float  cblas_snrm2(const __LAPACK_int N, const float *X, const __LAPACK_int incX) __LAPACK_ALIAS(cblas_snrm2);
float  cblas_sasum(const __LAPACK_int N, const float *X, const __LAPACK_int incX) __LAPACK_ALIAS(cblas_sasum);
double cblas_dnrm2(const __LAPACK_int N, const double *X, const __LAPACK_int incX) __LAPACK_ALIAS(cblas_dnrm2);
double cblas_dasum(const __LAPACK_int N, const double *X, const __LAPACK_int incX) __LAPACK_ALIAS(cblas_dasum);
float  cblas_scnrm2(const __LAPACK_int N, const void *X, const __LAPACK_int incX) __LAPACK_ALIAS(cblas_scnrm2);
float  cblas_scasum(const __LAPACK_int N, const void *X, const __LAPACK_int incX) __LAPACK_ALIAS(cblas_scasum);
double cblas_dznrm2(const __LAPACK_int N, const void *X, const __LAPACK_int incX) __LAPACK_ALIAS(cblas_dznrm2);
double cblas_dzasum(const __LAPACK_int N, const void *X, const __LAPACK_int incX) __LAPACK_ALIAS(cblas_dzasum);

CBLAS_INDEX cblas_isamax(const __LAPACK_int N, const float *X, const __LAPACK_int incX) __LAPACK_ALIAS(cblas_isamax);
CBLAS_INDEX cblas_idamax(const __LAPACK_int N, const double *X, const __LAPACK_int incX) __LAPACK_ALIAS(cblas_idamax);
CBLAS_INDEX cblas_icamax(const __LAPACK_int N, const void *X, const __LAPACK_int incX) __LAPACK_ALIAS(cblas_icamax);
CBLAS_INDEX cblas_izamax(const __LAPACK_int N, const void *X, const __LAPACK_int incX) __LAPACK_ALIAS(cblas_izamax);

void cblas_sswap(const __LAPACK_int N, float *X, const __LAPACK_int incX, float *Y, const __LAPACK_int incY) __LAPACK_ALIAS(cblas_sswap);
void cblas_scopy(const __LAPACK_int N, const float *X, const __LAPACK_int incX, float *Y, const __LAPACK_int incY) __LAPACK_ALIAS(cblas_scopy);
void cblas_saxpy(const __LAPACK_int N, const float alpha, const float *X, const __LAPACK_int incX, float *Y, const __LAPACK_int incY) __LAPACK_ALIAS(cblas_saxpy);
void cblas_sscal(const __LAPACK_int N, const float alpha, float *X, const __LAPACK_int incX) __LAPACK_ALIAS(cblas_sscal);
void cblas_srot(const __LAPACK_int N, float *X, const __LAPACK_int incX, float *Y, const __LAPACK_int incY, const float c, const float s) __LAPACK_ALIAS(cblas_srot);
void cblas_srotg(float *a, float *b, float *c, float *s) __LAPACK_ALIAS(cblas_srotg);

void cblas_dswap(const __LAPACK_int N, double *X, const __LAPACK_int incX, double *Y, const __LAPACK_int incY) __LAPACK_ALIAS(cblas_dswap);
void cblas_dcopy(const __LAPACK_int N, const double *X, const __LAPACK_int incX, double *Y, const __LAPACK_int incY) __LAPACK_ALIAS(cblas_dcopy);
void cblas_daxpy(const __LAPACK_int N, const double alpha, const double *X, const __LAPACK_int incX, double *Y, const __LAPACK_int incY) __LAPACK_ALIAS(cblas_daxpy);
void cblas_dscal(const __LAPACK_int N, const double alpha, double *X, const __LAPACK_int incX) __LAPACK_ALIAS(cblas_dscal);
void cblas_drot(const __LAPACK_int N, double *X, const __LAPACK_int incX, double *Y, const __LAPACK_int incY, const double c, const double s) __LAPACK_ALIAS(cblas_drot);
void cblas_drotg(double *a, double *b, double *c, double *s) __LAPACK_ALIAS(cblas_drotg);

void cblas_cswap(const __LAPACK_int N, void *X, const __LAPACK_int incX, void *Y, const __LAPACK_int incY) __LAPACK_ALIAS(cblas_cswap);
void cblas_ccopy(const __LAPACK_int N, const void *X, const __LAPACK_int incX, void *Y, const __LAPACK_int incY) __LAPACK_ALIAS(cblas_ccopy);
void cblas_caxpy(const __LAPACK_int N, const void *alpha, const void *X, const __LAPACK_int incX, void *Y, const __LAPACK_int incY) __LAPACK_ALIAS(cblas_caxpy);
void cblas_cscal(const __LAPACK_int N, const void *alpha, void *X, const __LAPACK_int incX) __LAPACK_ALIAS(cblas_cscal);
void cblas_csscal(const __LAPACK_int N, const float alpha, void *X, const __LAPACK_int incX) __LAPACK_ALIAS(cblas_csscal);

void cblas_zswap(const __LAPACK_int N, void *X, const __LAPACK_int incX, void *Y, const __LAPACK_int incY) __LAPACK_ALIAS(cblas_zswap);
void cblas_zcopy(const __LAPACK_int N, const void *X, const __LAPACK_int incX, void *Y, const __LAPACK_int incY) __LAPACK_ALIAS(cblas_zcopy);
void cblas_zaxpy(const __LAPACK_int N, const void *alpha, const void *X, const __LAPACK_int incX, void *Y, const __LAPACK_int incY) __LAPACK_ALIAS(cblas_zaxpy);
void cblas_zscal(const __LAPACK_int N, const void *alpha, void *X, const __LAPACK_int incX) __LAPACK_ALIAS(cblas_zscal);
void cblas_zdscal(const __LAPACK_int N, const double alpha, void *X, const __LAPACK_int incX) __LAPACK_ALIAS(cblas_zdscal);

/* Level 2 BLAS */
void cblas_sgemv(const enum CBLAS_ORDER Order, const enum CBLAS_TRANSPOSE TransA,
                 const __LAPACK_int M, const __LAPACK_int N, const float alpha,
                 const float *A, const __LAPACK_int lda, const float *X, const __LAPACK_int incX,
                 const float beta, float *Y, const __LAPACK_int incY) __LAPACK_ALIAS(cblas_sgemv);
void cblas_dgemv(const enum CBLAS_ORDER Order, const enum CBLAS_TRANSPOSE TransA,
                 const __LAPACK_int M, const __LAPACK_int N, const double alpha,
                 const double *A, const __LAPACK_int lda, const double *X, const __LAPACK_int incX,
                 const double beta, double *Y, const __LAPACK_int incY) __LAPACK_ALIAS(cblas_dgemv);
void cblas_cgemv(const enum CBLAS_ORDER Order, const enum CBLAS_TRANSPOSE TransA,
                 const __LAPACK_int M, const __LAPACK_int N, const void *alpha,
                 const void *A, const __LAPACK_int lda, const void *X, const __LAPACK_int incX,
                 const void *beta, void *Y, const __LAPACK_int incY) __LAPACK_ALIAS(cblas_cgemv);
void cblas_zgemv(const enum CBLAS_ORDER Order, const enum CBLAS_TRANSPOSE TransA,
                 const __LAPACK_int M, const __LAPACK_int N, const void *alpha,
                 const void *A, const __LAPACK_int lda, const void *X, const __LAPACK_int incX,
                 const void *beta, void *Y, const __LAPACK_int incY) __LAPACK_ALIAS(cblas_zgemv);

void cblas_sger(const enum CBLAS_ORDER Order, const __LAPACK_int M, const __LAPACK_int N,
                const float alpha, const float *X, const __LAPACK_int incX,
                const float *Y, const __LAPACK_int incY, float *A, const __LAPACK_int lda) __LAPACK_ALIAS(cblas_sger);
void cblas_dger(const enum CBLAS_ORDER Order, const __LAPACK_int M, const __LAPACK_int N,
                const double alpha, const double *X, const __LAPACK_int incX,
                const double *Y, const __LAPACK_int incY, double *A, const __LAPACK_int lda) __LAPACK_ALIAS(cblas_dger);
void cblas_cgeru(const enum CBLAS_ORDER Order, const __LAPACK_int M, const __LAPACK_int N,
                 const void *alpha, const void *X, const __LAPACK_int incX,
                 const void *Y, const __LAPACK_int incY, void *A, const __LAPACK_int lda) __LAPACK_ALIAS(cblas_cgeru);
void cblas_cgerc(const enum CBLAS_ORDER Order, const __LAPACK_int M, const __LAPACK_int N,
                 const void *alpha, const void *X, const __LAPACK_int incX,
                 const void *Y, const __LAPACK_int incY, void *A, const __LAPACK_int lda) __LAPACK_ALIAS(cblas_cgerc);
void cblas_zgeru(const enum CBLAS_ORDER Order, const __LAPACK_int M, const __LAPACK_int N,
                 const void *alpha, const void *X, const __LAPACK_int incX,
                 const void *Y, const __LAPACK_int incY, void *A, const __LAPACK_int lda) __LAPACK_ALIAS(cblas_zgeru);
void cblas_zgerc(const enum CBLAS_ORDER Order, const __LAPACK_int M, const __LAPACK_int N,
                 const void *alpha, const void *X, const __LAPACK_int incX,
                 const void *Y, const __LAPACK_int incY, void *A, const __LAPACK_int lda) __LAPACK_ALIAS(cblas_zgerc);

void cblas_strsv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo,
                 const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag,
                 const __LAPACK_int N, const float *A, const __LAPACK_int lda,
                 float *X, const __LAPACK_int incX) __LAPACK_ALIAS(cblas_strsv);
void cblas_dtrsv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo,
                 const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag,
                 const __LAPACK_int N, const double *A, const __LAPACK_int lda,
                 double *X, const __LAPACK_int incX) __LAPACK_ALIAS(cblas_dtrsv);

/* Level 3 BLAS */
void cblas_sgemm(const enum CBLAS_ORDER Order, const enum CBLAS_TRANSPOSE TransA,
                 const enum CBLAS_TRANSPOSE TransB, const __LAPACK_int M, const __LAPACK_int N,
                 const __LAPACK_int K, const float alpha, const float *A, const __LAPACK_int lda,
                 const float *B, const __LAPACK_int ldb, const float beta, float *C,
                 const __LAPACK_int ldc) __LAPACK_ALIAS(cblas_sgemm);
void cblas_dgemm(const enum CBLAS_ORDER Order, const enum CBLAS_TRANSPOSE TransA,
                 const enum CBLAS_TRANSPOSE TransB, const __LAPACK_int M, const __LAPACK_int N,
                 const __LAPACK_int K, const double alpha, const double *A, const __LAPACK_int lda,
                 const double *B, const __LAPACK_int ldb, const double beta, double *C,
                 const __LAPACK_int ldc) __LAPACK_ALIAS(cblas_dgemm);
void cblas_cgemm(const enum CBLAS_ORDER Order, const enum CBLAS_TRANSPOSE TransA,
                 const enum CBLAS_TRANSPOSE TransB, const __LAPACK_int M, const __LAPACK_int N,
                 const __LAPACK_int K, const void *alpha, const void *A, const __LAPACK_int lda,
                 const void *B, const __LAPACK_int ldb, const void *beta, void *C,
                 const __LAPACK_int ldc) __LAPACK_ALIAS(cblas_cgemm);
void cblas_zgemm(const enum CBLAS_ORDER Order, const enum CBLAS_TRANSPOSE TransA,
                 const enum CBLAS_TRANSPOSE TransB, const __LAPACK_int M, const __LAPACK_int N,
                 const __LAPACK_int K, const void *alpha, const void *A, const __LAPACK_int lda,
                 const void *B, const __LAPACK_int ldb, const void *beta, void *C,
                 const __LAPACK_int ldc) __LAPACK_ALIAS(cblas_zgemm);

void cblas_ssymm(const enum CBLAS_ORDER Order, const enum CBLAS_SIDE Side, const enum CBLAS_UPLO Uplo,
                 const __LAPACK_int M, const __LAPACK_int N, const float alpha,
                 const float *A, const __LAPACK_int lda, const float *B, const __LAPACK_int ldb,
                 const float beta, float *C, const __LAPACK_int ldc) __LAPACK_ALIAS(cblas_ssymm);
void cblas_dsymm(const enum CBLAS_ORDER Order, const enum CBLAS_SIDE Side, const enum CBLAS_UPLO Uplo,
                 const __LAPACK_int M, const __LAPACK_int N, const double alpha,
                 const double *A, const __LAPACK_int lda, const double *B, const __LAPACK_int ldb,
                 const double beta, double *C, const __LAPACK_int ldc) __LAPACK_ALIAS(cblas_dsymm);

void cblas_ssyrk(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE Trans,
                 const __LAPACK_int N, const __LAPACK_int K, const float alpha,
                 const float *A, const __LAPACK_int lda, const float beta, float *C,
                 const __LAPACK_int ldc) __LAPACK_ALIAS(cblas_ssyrk);
void cblas_dsyrk(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE Trans,
                 const __LAPACK_int N, const __LAPACK_int K, const double alpha,
                 const double *A, const __LAPACK_int lda, const double beta, double *C,
                 const __LAPACK_int ldc) __LAPACK_ALIAS(cblas_dsyrk);
void cblas_csyrk(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE Trans,
                 const __LAPACK_int N, const __LAPACK_int K, const void *alpha,
                 const void *A, const __LAPACK_int lda, const void *beta, void *C,
                 const __LAPACK_int ldc) __LAPACK_ALIAS(cblas_csyrk);
void cblas_zsyrk(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE Trans,
                 const __LAPACK_int N, const __LAPACK_int K, const void *alpha,
                 const void *A, const __LAPACK_int lda, const void *beta, void *C,
                 const __LAPACK_int ldc) __LAPACK_ALIAS(cblas_zsyrk);

void cblas_strsm(const enum CBLAS_ORDER Order, const enum CBLAS_SIDE Side, const enum CBLAS_UPLO Uplo,
                 const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag,
                 const __LAPACK_int M, const __LAPACK_int N, const float alpha,
                 const float *A, const __LAPACK_int lda, float *B, const __LAPACK_int ldb) __LAPACK_ALIAS(cblas_strsm);
void cblas_dtrsm(const enum CBLAS_ORDER Order, const enum CBLAS_SIDE Side, const enum CBLAS_UPLO Uplo,
                 const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag,
                 const __LAPACK_int M, const __LAPACK_int N, const double alpha,
                 const double *A, const __LAPACK_int lda, double *B, const __LAPACK_int ldb) __LAPACK_ALIAS(cblas_dtrsm);
void cblas_ctrsm(const enum CBLAS_ORDER Order, const enum CBLAS_SIDE Side, const enum CBLAS_UPLO Uplo,
                 const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag,
                 const __LAPACK_int M, const __LAPACK_int N, const void *alpha,
                 const void *A, const __LAPACK_int lda, void *B, const __LAPACK_int ldb) __LAPACK_ALIAS(cblas_ctrsm);
void cblas_ztrsm(const enum CBLAS_ORDER Order, const enum CBLAS_SIDE Side, const enum CBLAS_UPLO Uplo,
                 const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag,
                 const __LAPACK_int M, const __LAPACK_int N, const void *alpha,
                 const void *A, const __LAPACK_int lda, void *B, const __LAPACK_int ldb) __LAPACK_ALIAS(cblas_ztrsm);

void cblas_strmm(const enum CBLAS_ORDER Order, const enum CBLAS_SIDE Side, const enum CBLAS_UPLO Uplo,
                 const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag,
                 const __LAPACK_int M, const __LAPACK_int N, const float alpha,
                 const float *A, const __LAPACK_int lda, float *B, const __LAPACK_int ldb) __LAPACK_ALIAS(cblas_strmm);
void cblas_dtrmm(const enum CBLAS_ORDER Order, const enum CBLAS_SIDE Side, const enum CBLAS_UPLO Uplo,
                 const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag,
                 const __LAPACK_int M, const __LAPACK_int N, const double alpha,
                 const double *A, const __LAPACK_int lda, double *B, const __LAPACK_int ldb) __LAPACK_ALIAS(cblas_dtrmm);

#ifdef __cplusplus
}
#endif

#endif /* _KIDO_CBLAS_H_ */

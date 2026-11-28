/* SPDX-License-Identifier: Apache-2.0
 * Copyright (c) 2026 The kido authors
 *
 * Clean-room vDSP header for KidoDarwin darwin-sdk.
 */

#ifndef _KIDO_VDSP_H_
#define _KIDO_VDSP_H_

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef unsigned long vDSP_Length;
typedef long long vDSP_Stride;
typedef int FFTDirection;
typedef int FFTRadix;

enum {
    kFFTDirection_Forward = +1,
    kFFTDirection_Inverse = -1,
    FFT_FORWARD = kFFTDirection_Forward,
    FFT_INVERSE = kFFTDirection_Inverse
};

enum {
    kFFTRadix2 = 0,
    kFFTRadix3 = 1,
    kFFTRadix5 = 2,
    FFT_RADIX2 = kFFTRadix2,
    FFT_RADIX3 = kFFTRadix3,
    FFT_RADIX5 = kFFTRadix5
};

typedef struct DSPSplitComplex {
    float *realp;
    float *imagp;
} DSPSplitComplex;

typedef struct DSPDoubleSplitComplex {
    double *realp;
    double *imagp;
} DSPDoubleSplitComplex;

typedef struct OpaqueFFTSetup *FFTSetup;
typedef struct OpaqueFFTSetupD *FFTSetupD;

/* Single precision */
extern void vDSP_vadd(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, float *C, vDSP_Stride IC, vDSP_Length N);
extern void vDSP_vsub(const float *B, vDSP_Stride IB, const float *A, vDSP_Stride IA, float *C, vDSP_Stride IC, vDSP_Length N);
extern void vDSP_vmul(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, float *C, vDSP_Stride IC, vDSP_Length N);
extern void vDSP_vdiv(const float *B, vDSP_Stride IB, const float *A, vDSP_Stride IA, float *C, vDSP_Stride IC, vDSP_Length N);
extern void vDSP_vma(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, const float *C, vDSP_Stride IC, float *D, vDSP_Stride ID, vDSP_Length N);
extern void vDSP_vsma(const float *A, vDSP_Stride IA, const float *B, const float *C, vDSP_Stride IC, float *D, vDSP_Stride ID, vDSP_Length N);
extern void vDSP_vsadd(const float *A, vDSP_Stride IA, const float *B, float *C, vDSP_Stride IC, vDSP_Length N);
extern void vDSP_vsmul(const float *A, vDSP_Stride IA, const float *B, float *C, vDSP_Stride IC, vDSP_Length N);
extern void vDSP_dotpr(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, float *C, vDSP_Length N);
extern void vDSP_svesq(const float *A, vDSP_Stride IA, float *C, vDSP_Length N);
extern void vDSP_sve(const float *A, vDSP_Stride IA, float *C, vDSP_Length N);
extern void vDSP_meanv(const float *A, vDSP_Stride IA, float *C, vDSP_Length N);
extern void vDSP_maxv(const float *A, vDSP_Stride IA, float *C, vDSP_Length N);
extern void vDSP_minv(const float *A, vDSP_Stride IA, float *C, vDSP_Length N);
extern void vDSP_vclip(const float *A, vDSP_Stride IA, const float *B, const float *C, float *D, vDSP_Stride ID, vDSP_Length N);
extern void vDSP_vabs(const float *A, vDSP_Stride IA, float *C, vDSP_Stride IC, vDSP_Length N);
extern void vDSP_vneg(const float *A, vDSP_Stride IA, float *C, vDSP_Stride IC, vDSP_Length N);
extern void vDSP_vclr(float *C, vDSP_Stride IC, vDSP_Length N);
extern void vDSP_vfill(const float *A, float *C, vDSP_Stride IC, vDSP_Length N);
extern void vDSP_mmul(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, float *C, vDSP_Stride IC, vDSP_Length M, vDSP_Length N, vDSP_Length P);
extern void vDSP_mtrans(const float *A, vDSP_Stride IA, float *C, vDSP_Stride IC, vDSP_Length M, vDSP_Length N);

/* Double precision */
extern void vDSP_vaddD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, double *C, vDSP_Stride IC, vDSP_Length N);
extern void vDSP_vsubD(const double *B, vDSP_Stride IB, const double *A, vDSP_Stride IA, double *C, vDSP_Stride IC, vDSP_Length N);
extern void vDSP_vmulD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, double *C, vDSP_Stride IC, vDSP_Length N);
extern void vDSP_vdivD(const double *B, vDSP_Stride IB, const double *A, vDSP_Stride IA, double *C, vDSP_Stride IC, vDSP_Length N);
extern void vDSP_vmaD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, const double *C, vDSP_Stride IC, double *D, vDSP_Stride ID, vDSP_Length N);
extern void vDSP_vsmaD(const double *A, vDSP_Stride IA, const double *B, const double *C, vDSP_Stride IC, double *D, vDSP_Stride ID, vDSP_Length N);
extern void vDSP_vsaddD(const double *A, vDSP_Stride IA, const double *B, double *C, vDSP_Stride IC, vDSP_Length N);
extern void vDSP_vsmulD(const double *A, vDSP_Stride IA, const double *B, double *C, vDSP_Stride IC, vDSP_Length N);
extern void vDSP_dotprD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, double *C, vDSP_Length N);
extern void vDSP_svesqD(const double *A, vDSP_Stride IA, double *C, vDSP_Length N);
extern void vDSP_sveD(const double *A, vDSP_Stride IA, double *C, vDSP_Length N);
extern void vDSP_meanvD(const double *A, vDSP_Stride IA, double *C, vDSP_Length N);
extern void vDSP_maxvD(const double *A, vDSP_Stride IA, double *C, vDSP_Length N);
extern void vDSP_minvD(const double *A, vDSP_Stride IA, double *C, vDSP_Length N);
extern void vDSP_vclipD(const double *A, vDSP_Stride IA, const double *B, const double *C, double *D, vDSP_Stride ID, vDSP_Length N);
extern void vDSP_vabsD(const double *A, vDSP_Stride IA, double *C, vDSP_Stride IC, vDSP_Length N);
extern void vDSP_vnegD(const double *A, vDSP_Stride IA, double *C, vDSP_Stride IC, vDSP_Length N);
extern void vDSP_vclrD(double *C, vDSP_Stride IC, vDSP_Length N);
extern void vDSP_vfillD(const double *A, double *C, vDSP_Stride IC, vDSP_Length N);
extern void vDSP_mmulD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, double *C, vDSP_Stride IC, vDSP_Length M, vDSP_Length N, vDSP_Length P);
extern void vDSP_mtransD(const double *A, vDSP_Stride IA, double *C, vDSP_Stride IC, vDSP_Length M, vDSP_Length N);

/* FFT */
extern FFTSetup  vDSP_create_fftsetup(vDSP_Length log2n, FFTRadix radix);
extern void      vDSP_destroy_fftsetup(FFTSetup setup);
extern void      vDSP_fft_zip(FFTSetup setup, const DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length log2n, FFTDirection direction);
extern void      vDSP_fft_zrip(FFTSetup setup, const DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length log2n, FFTDirection direction);
extern FFTSetupD vDSP_create_fftsetupD(vDSP_Length log2n, FFTRadix radix);
extern void      vDSP_destroy_fftsetupD(FFTSetupD setup);
extern void      vDSP_fft_zipD(FFTSetupD setup, const DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length log2n, FFTDirection direction);
extern void      vDSP_fft_zripD(FFTSetupD setup, const DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length log2n, FFTDirection direction);

#ifdef __cplusplus
}
#endif

#endif /* _KIDO_VDSP_H_ */

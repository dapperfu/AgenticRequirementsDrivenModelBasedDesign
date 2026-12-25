/*
 * DevkitBench.c
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "DevkitBench".
 *
 * Model version              : 1.1
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Fri Dec 25 12:08:54 2026
 *
 * Target selection: devkit_MPC5744P_tlc.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "DevkitBench.h"
#include "xcp.h"
#include "rtwtypes.h"
#include <string.h>
#include "rt_nonfinite.h"
#include <math.h>
#include "DevkitBench_private.h"

/* Exported block signals */
uint32_T XCP_MEAS(slow_overruns, "xcp");                /* '<S7>/SlowMiss' */
uint32_T XCP_MEAS(uart_rx_count, "xcp");                /* '<S6>/UartCount' */
extern __typeof__(capture_hz) XCP_MEAS(capture_hz, "xcp");
uint32_T capture_hz[2];                /* '<S6>/CaptureHz' */
extern __typeof__(capture_permille) XCP_MEAS(capture_permille, "xcp");
uint32_T capture_permille[2];          /* '<S6>/CaptureHz' */
uint32_T XCP_MEAS(can1_rx_count, "xcp");                /* '<S6>/Can1Count' */
uint32_T XCP_MEAS(slow_ticks, "xcp");                   /* '<S4>/Timing' */
uint32_T XCP_MEAS(slow_max_ticks, "xcp");               /* '<S4>/Timing' */
extern __typeof__(task_response_us) XCP_MEAS(task_response_us, "xcp");
uint32_T task_response_us[6];          /* '<S4>/Timing' */
extern __typeof__(task_max_us) XCP_MEAS(task_max_us, "xcp");
uint32_T task_max_us[6];               /* '<S4>/Timing' */
extern __typeof__(task_deadline_miss) XCP_MEAS(task_deadline_miss, "xcp");
uint32_T task_deadline_miss[6];        /* '<S4>/Timing' */
extern __typeof__(task_stack_high_water) XCP_MEAS(task_stack_high_water, "xcp");
uint32_T task_stack_high_water[6];     /* '<S4>/Timing' */
real32_T XCP_MEAS(slow_acc, "xcp");                     /* '<S7>/SlowAlg' */
real32_T XCP_MEAS(algorithm_out, "xcp");                /* '<S5>/IirPid' */
extern __typeof__(task_cpu_utilization) XCP_MEAS(task_cpu_utilization, "xcp");
real32_T task_cpu_utilization[6];      /* '<S4>/Timing' */
extern __typeof__(task_jitter_us) XCP_MEAS(task_jitter_us, "xcp");
int32_T task_jitter_us[6];             /* '<S4>/Timing' */
uint16_T XCP_MEAS(pot_raw, "xcp");                      /* '<S1>/PackAdc' */
extern __typeof__(adc_ext) XCP_MEAS(adc_ext, "xcp");
uint16_T adc_ext[2];                   /* '<S1>/PackAdc' */
uint8_T XCP_MEAS(heartbeat, "xcp");                     /* '<S7>/Heartbeat' */
uint8_T XCP_MEAS(gpio_in, "xcp");                       /* '<S3>/RgbGpio' */

/* Exported block states */
real32_T XCP_CAL(gain);                         /* '<Root>/DSM_gain' */
extern __typeof__(compare_hz) XCP_CAL(compare_hz);
uint32_T compare_hz[2];                /* '<Root>/DSM_compare_hz' */
extern __typeof__(pwm_hz) XCP_CAL(pwm_hz);
uint32_T pwm_hz[4];                    /* '<Root>/DSM_pwm_hz' */
uint32_T XCP_CAL(workload);                     /* '<Root>/DSM_workload' */
extern __typeof__(pwm) XCP_CAL(pwm);
uint16_T pwm[4];                       /* '<Root>/DSM_pwm' */
uint8_T XCP_CAL(gpio_out);                      /* '<Root>/DSM_gpio_out' */
uint8_T XCP_CAL(rgb_b);                         /* '<Root>/DSM_rgb_b' */
uint8_T XCP_CAL(rgb_g);                         /* '<Root>/DSM_rgb_g' */
uint8_T XCP_CAL(rgb_mode);                      /* '<Root>/DSM_rgb_mode' */
uint8_T XCP_CAL(rgb_r);                         /* '<Root>/DSM_rgb_r' */

/* Block signals (default storage) */
B_DevkitBench_T DevkitBench_B;

/* Block states (default storage) */
DW_DevkitBench_T DevkitBench_DW;

/* Real-time model */
static RT_MODEL_DevkitBench_T DevkitBench_M_;
RT_MODEL_DevkitBench_T *const DevkitBench_M = &DevkitBench_M_;

/* Forward declaration for local functions */
static void FFTImplementationCallback_doHal(const real32_T x[128], int32_T
  xoffInit, creal32_T y[128]);

/* Function for MATLAB Function: '<S7>/SlowAlg' */
static void FFTImplementationCallback_doHal(const real32_T x[128], int32_T
  xoffInit, creal32_T y[128])
{
  int32_T b_i;
  int32_T iDelta;
  int32_T iheight;
  int32_T ix;
  int32_T j;
  int32_T k;
  real32_T temp2_im;
  real32_T temp2_re;
  real32_T temp_im;
  real32_T temp_re;
  real32_T y_im_tmp;
  real32_T y_im_tmp_0;
  real32_T y_im_tmp_1;
  real32_T y_im_tmp_2;
  static const int8_T b[64] = { 1, 33, 17, 49, 9, 41, 25, 57, 5, 37, 21, 53, 13,
    45, 29, 61, 3, 35, 19, 51, 11, 43, 27, 59, 7, 39, 23, 55, 15, 47, 31, 63, 2,
    34, 18, 50, 10, 42, 26, 58, 6, 38, 22, 54, 14, 46, 30, 62, 4, 36, 20, 52, 12,
    44, 28, 60, 8, 40, 24, 56, 16, 48, 32, 64 };

  static const real32_T c[32] = { 1.0F, 0.9951847F, 0.98078525F, 0.95694035F,
    0.9238795F, 0.88192123F, 0.8314696F, 0.77301043F, 0.70710677F, 0.63439333F,
    0.55557024F, 0.47139674F, 0.38268346F, 0.29028466F, 0.19509032F, 0.09801714F,
    0.0F, -0.09801714F, -0.19509032F, -0.29028466F, -0.38268346F, -0.47139674F,
    -0.55557024F, -0.63439333F, -0.70710677F, -0.77301043F, -0.8314696F,
    -0.88192123F, -0.9238795F, -0.95694035F, -0.98078525F, -0.9951847F };

  static const real32_T d[32] = { 0.0F, -0.09801714F, -0.19509032F, -0.29028466F,
    -0.38268346F, -0.47139674F, -0.55557024F, -0.63439333F, -0.70710677F,
    -0.77301043F, -0.8314696F, -0.88192123F, -0.9238795F, -0.95694035F,
    -0.98078525F, -0.9951847F, -1.0F, -0.9951847F, -0.98078525F, -0.95694035F,
    -0.9238795F, -0.88192123F, -0.8314696F, -0.77301043F, -0.70710677F,
    -0.63439333F, -0.55557024F, -0.47139674F, -0.38268346F, -0.29028466F,
    -0.19509032F, -0.09801714F };

  static const int8_T g_0[64] = { 1, 64, 63, 62, 61, 60, 59, 58, 57, 56, 55, 54,
    53, 52, 51, 50, 49, 48, 47, 46, 45, 44, 43, 42, 41, 40, 39, 38, 37, 36, 35,
    34, 33, 32, 31, 30, 29, 28, 27, 26, 25, 24, 23, 22, 21, 20, 19, 18, 17, 16,
    15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2 };

  static const creal32_T reconVar1[64] = { { 1.0F,/* re */
      -1.0F                            /* im */
    }, { 0.9509323F,                   /* re */
      -0.99879545F                     /* im */
    }, { 0.90198284F,                  /* re */
      -0.9951847F                      /* im */
    }, { 0.8532695F,                   /* re */
      -0.9891765F                      /* im */
    }, { 0.8049097F,                   /* re */
      -0.98078525F                     /* im */
    }, { 0.7570198F,                   /* re */
      -0.97003126F                     /* im */
    }, { 0.70971537F,                  /* re */
      -0.95694035F                     /* im */
    }, { 0.66311014F,                  /* re */
      -0.94154406F                     /* im */
    }, { 0.61731654F,                  /* re */
      -0.9238795F                      /* im */
    }, { 0.5724449F,                   /* re */
      -0.9039893F                      /* im */
    }, { 0.52860326F,                  /* re */
      -0.88192123F                     /* im */
    }, { 0.48589724F,                  /* re */
      -0.8577286F                      /* im */
    }, { 0.44442976F,                  /* re */
      -0.8314696F                      /* im */
    }, { 0.4043007F,                   /* re */
      -0.8032075F                      /* im */
    }, { 0.36560667F,                  /* re */
      -0.77301043F                     /* im */
    }, { 0.32844102F,                  /* re */
      -0.7409511F                      /* im */
    }, { 0.29289323F,                  /* re */
      -0.70710677F                     /* im */
    }, { 0.25904888F,                  /* re */
      -0.671559F                       /* im */
    }, { 0.22698957F,                  /* re */
      -0.63439333F                     /* im */
    }, { 0.19679248F,                  /* re */
      -0.5956993F                      /* im */
    }, { 0.1685304F,                   /* re */
      -0.55557024F                     /* im */
    }, { 0.1422714F,                   /* re */
      -0.51410276F                     /* im */
    }, { 0.11807877F,                  /* re */
      -0.47139674F                     /* im */
    }, { 0.096010685F,                 /* re */
      -0.42755508F                     /* im */
    }, { 0.076120496F,                 /* re */
      -0.38268346F                     /* im */
    }, { 0.058455944F,                 /* re */
      -0.33688986F                     /* im */
    }, { 0.043059647F,                 /* re */
      -0.29028466F                     /* im */
    }, { 0.029968739F,                 /* re */
      -0.2429802F                      /* im */
    }, { 0.01921475F,                  /* re */
      -0.19509032F                     /* im */
    }, { 0.010823488F,                 /* re */
      -0.14673047F                     /* im */
    }, { 0.0048152804F,                /* re */
      -0.09801714F                     /* im */
    }, { 0.0012045503F,                /* re */
      -0.049067676F                    /* im */
    }, { 0.0F,                         /* re */
      -0.0F                            /* im */
    }, { 0.0012045503F,                /* re */
      0.049067676F                     /* im */
    }, { 0.0048152804F,                /* re */
      0.09801714F                      /* im */
    }, { 0.010823488F,                 /* re */
      0.14673047F                      /* im */
    }, { 0.01921475F,                  /* re */
      0.19509032F                      /* im */
    }, { 0.029968739F,                 /* re */
      0.2429802F                       /* im */
    }, { 0.043059647F,                 /* re */
      0.29028466F                      /* im */
    }, { 0.058455944F,                 /* re */
      0.33688986F                      /* im */
    }, { 0.076120496F,                 /* re */
      0.38268346F                      /* im */
    }, { 0.096010685F,                 /* re */
      0.42755508F                      /* im */
    }, { 0.11807877F,                  /* re */
      0.47139674F                      /* im */
    }, { 0.1422714F,                   /* re */
      0.51410276F                      /* im */
    }, { 0.1685304F,                   /* re */
      0.55557024F                      /* im */
    }, { 0.19679248F,                  /* re */
      0.5956993F                       /* im */
    }, { 0.22698957F,                  /* re */
      0.63439333F                      /* im */
    }, { 0.25904888F,                  /* re */
      0.671559F                        /* im */
    }, { 0.29289323F,                  /* re */
      0.70710677F                      /* im */
    }, { 0.32844102F,                  /* re */
      0.7409511F                       /* im */
    }, { 0.36560667F,                  /* re */
      0.77301043F                      /* im */
    }, { 0.4043007F,                   /* re */
      0.8032075F                       /* im */
    }, { 0.44442976F,                  /* re */
      0.8314696F                       /* im */
    }, { 0.48589724F,                  /* re */
      0.8577286F                       /* im */
    }, { 0.52860326F,                  /* re */
      0.88192123F                      /* im */
    }, { 0.5724449F,                   /* re */
      0.9039893F                       /* im */
    }, { 0.61731654F,                  /* re */
      0.9238795F                       /* im */
    }, { 0.66311014F,                  /* re */
      0.94154406F                      /* im */
    }, { 0.70971537F,                  /* re */
      0.95694035F                      /* im */
    }, { 0.7570198F,                   /* re */
      0.97003126F                      /* im */
    }, { 0.8049097F,                   /* re */
      0.98078525F                      /* im */
    }, { 0.8532695F,                   /* re */
      0.9891765F                       /* im */
    }, { 0.90198284F,                  /* re */
      0.9951847F                       /* im */
    }, { 0.9509323F,                   /* re */
      0.99879545F                      /* im */
    } };

  static const creal32_T reconVar2[64] = { { 1.0F,/* re */
      1.0F                             /* im */
    }, { 1.0490677F,                   /* re */
      0.99879545F                      /* im */
    }, { 1.0980171F,                   /* re */
      0.9951847F                       /* im */
    }, { 1.1467304F,                   /* re */
      0.9891765F                       /* im */
    }, { 1.1950903F,                   /* re */
      0.98078525F                      /* im */
    }, { 1.2429802F,                   /* re */
      0.97003126F                      /* im */
    }, { 1.2902846F,                   /* re */
      0.95694035F                      /* im */
    }, { 1.3368899F,                   /* re */
      0.94154406F                      /* im */
    }, { 1.3826835F,                   /* re */
      0.9238795F                       /* im */
    }, { 1.4275551F,                   /* re */
      0.9039893F                       /* im */
    }, { 1.4713967F,                   /* re */
      0.88192123F                      /* im */
    }, { 1.5141027F,                   /* re */
      0.8577286F                       /* im */
    }, { 1.5555702F,                   /* re */
      0.8314696F                       /* im */
    }, { 1.5956993F,                   /* re */
      0.8032075F                       /* im */
    }, { 1.6343933F,                   /* re */
      0.77301043F                      /* im */
    }, { 1.671559F,                    /* re */
      0.7409511F                       /* im */
    }, { 1.7071068F,                   /* re */
      0.70710677F                      /* im */
    }, { 1.7409511F,                   /* re */
      0.671559F                        /* im */
    }, { 1.7730105F,                   /* re */
      0.63439333F                      /* im */
    }, { 1.8032075F,                   /* re */
      0.5956993F                       /* im */
    }, { 1.8314695F,                   /* re */
      0.55557024F                      /* im */
    }, { 1.8577286F,                   /* re */
      0.51410276F                      /* im */
    }, { 1.8819213F,                   /* re */
      0.47139674F                      /* im */
    }, { 1.9039893F,                   /* re */
      0.42755508F                      /* im */
    }, { 1.9238795F,                   /* re */
      0.38268346F                      /* im */
    }, { 1.941544F,                    /* re */
      0.33688986F                      /* im */
    }, { 1.9569404F,                   /* re */
      0.29028466F                      /* im */
    }, { 1.9700313F,                   /* re */
      0.2429802F                       /* im */
    }, { 1.9807853F,                   /* re */
      0.19509032F                      /* im */
    }, { 1.9891765F,                   /* re */
      0.14673047F                      /* im */
    }, { 1.9951847F,                   /* re */
      0.09801714F                      /* im */
    }, { 1.9987955F,                   /* re */
      0.049067676F                     /* im */
    }, { 2.0F,                         /* re */
      0.0F                             /* im */
    }, { 1.9987955F,                   /* re */
      -0.049067676F                    /* im */
    }, { 1.9951847F,                   /* re */
      -0.09801714F                     /* im */
    }, { 1.9891765F,                   /* re */
      -0.14673047F                     /* im */
    }, { 1.9807853F,                   /* re */
      -0.19509032F                     /* im */
    }, { 1.9700313F,                   /* re */
      -0.2429802F                      /* im */
    }, { 1.9569404F,                   /* re */
      -0.29028466F                     /* im */
    }, { 1.941544F,                    /* re */
      -0.33688986F                     /* im */
    }, { 1.9238795F,                   /* re */
      -0.38268346F                     /* im */
    }, { 1.9039893F,                   /* re */
      -0.42755508F                     /* im */
    }, { 1.8819213F,                   /* re */
      -0.47139674F                     /* im */
    }, { 1.8577286F,                   /* re */
      -0.51410276F                     /* im */
    }, { 1.8314695F,                   /* re */
      -0.55557024F                     /* im */
    }, { 1.8032075F,                   /* re */
      -0.5956993F                      /* im */
    }, { 1.7730105F,                   /* re */
      -0.63439333F                     /* im */
    }, { 1.7409511F,                   /* re */
      -0.671559F                       /* im */
    }, { 1.7071068F,                   /* re */
      -0.70710677F                     /* im */
    }, { 1.671559F,                    /* re */
      -0.7409511F                      /* im */
    }, { 1.6343933F,                   /* re */
      -0.77301043F                     /* im */
    }, { 1.5956993F,                   /* re */
      -0.8032075F                      /* im */
    }, { 1.5555702F,                   /* re */
      -0.8314696F                      /* im */
    }, { 1.5141027F,                   /* re */
      -0.8577286F                      /* im */
    }, { 1.4713967F,                   /* re */
      -0.88192123F                     /* im */
    }, { 1.4275551F,                   /* re */
      -0.9039893F                      /* im */
    }, { 1.3826835F,                   /* re */
      -0.9238795F                      /* im */
    }, { 1.3368899F,                   /* re */
      -0.94154406F                     /* im */
    }, { 1.2902846F,                   /* re */
      -0.95694035F                     /* im */
    }, { 1.2429802F,                   /* re */
      -0.97003126F                     /* im */
    }, { 1.1950903F,                   /* re */
      -0.98078525F                     /* im */
    }, { 1.1467304F,                   /* re */
      -0.9891765F                      /* im */
    }, { 1.0980171F,                   /* re */
      -0.9951847F                      /* im */
    }, { 1.0490677F,                   /* re */
      -0.99879545F                     /* im */
    } };

  for (iDelta = 0; iDelta < 64; iDelta++) {
    ix = (iDelta << 1) + xoffInit;
    k = b[iDelta] - 1;
    y[k].re = x[ix];
    y[k].im = x[ix + 1];
  }

  for (iDelta = 0; iDelta <= 62; iDelta += 2) {
    temp_re = y[iDelta + 1].re;
    temp2_re = y[iDelta + 1].im;
    temp2_im = y[iDelta].re;
    temp_im = y[iDelta].im;
    y[iDelta + 1].re = temp2_im - temp_re;
    y[iDelta + 1].im = temp_im - temp2_re;
    y[iDelta].re = temp2_im + temp_re;
    y[iDelta].im = temp_im + temp2_re;
  }

  iDelta = 2;
  ix = 4;
  k = 16;
  iheight = 61;
  while (k > 0) {
    int32_T istart;
    int32_T temp_re_tmp;
    for (b_i = 0; b_i < iheight; b_i += ix) {
      temp_re_tmp = b_i + iDelta;
      temp_re = y[temp_re_tmp].re;
      temp_im = y[temp_re_tmp].im;
      y[temp_re_tmp].re = y[b_i].re - temp_re;
      y[temp_re_tmp].im = y[b_i].im - temp_im;
      y[b_i].re += temp_re;
      y[b_i].im += temp_im;
    }

    istart = 1;
    for (j = k; j < 32; j += k) {
      int32_T ihi;
      temp2_re = c[j];
      temp2_im = d[j];
      b_i = istart;
      ihi = istart + iheight;
      while (b_i < ihi) {
        temp_re_tmp = b_i + iDelta;
        temp_im = y[temp_re_tmp].im;
        y_im_tmp = y[temp_re_tmp].re;
        temp_re = y_im_tmp * temp2_re - temp_im * temp2_im;
        temp_im = temp_im * temp2_re + y_im_tmp * temp2_im;
        y[temp_re_tmp].re = y[b_i].re - temp_re;
        y[temp_re_tmp].im = y[b_i].im - temp_im;
        y[b_i].re += temp_re;
        y[b_i].im += temp_im;
        b_i += ix;
      }

      istart++;
    }

    k >>= 1;
    iDelta = ix;
    ix += ix;
    iheight -= iDelta;
  }

  temp_re = y[0].re;
  temp_im = y[0].im;
  y_im_tmp = y[0].re - y[0].im;
  temp2_re = (-y[0].re + y[0].im) + y_im_tmp;
  y_im_tmp_1 = y[0].re - (-y[0].im);
  y[0].re = (y_im_tmp_1 + y_im_tmp_1) * 0.5F;
  y[0].im = 0.5F * temp2_re;
  y[64].re = (y_im_tmp + y_im_tmp) * 0.5F;
  y[64].im = ((temp_re + temp_im) + (-temp_re - temp_im)) * 0.5F;
  for (iDelta = 0; iDelta < 31; iDelta++) {
    int8_T g;
    temp_re = y[iDelta + 1].re;
    temp_im = y[iDelta + 1].im;
    g = g_0[iDelta + 1];
    temp2_re = y[g - 1].re;
    temp2_im = y[g - 1].im;
    y_im_tmp = reconVar1[iDelta + 1].re;
    y_im_tmp_0 = reconVar1[iDelta + 1].im;
    y_im_tmp_1 = reconVar2[iDelta + 1].re;
    y_im_tmp_2 = reconVar2[iDelta + 1].im;
    y[iDelta + 1].re = ((temp_re * y_im_tmp - temp_im * y_im_tmp_0) +
                        (y_im_tmp_1 * temp2_re - y_im_tmp_2 * -temp2_im)) * 0.5F;
    y[iDelta + 1].im = ((temp_re * y_im_tmp_0 + temp_im * y_im_tmp) +
                        (y_im_tmp_2 * temp2_re + y_im_tmp_1 * -temp2_im)) * 0.5F;
    y[iDelta + 65].re = ((y_im_tmp_1 * temp_re - y_im_tmp_2 * temp_im) +
                         (y_im_tmp * temp2_re - y_im_tmp_0 * -temp2_im)) * 0.5F;
    y[iDelta + 65].im = ((y_im_tmp_2 * temp_re + y_im_tmp_1 * temp_im) +
                         (y_im_tmp_0 * temp2_re + y_im_tmp * -temp2_im)) * 0.5F;
    y_im_tmp_1 = reconVar1[g - 1].im;
    y_im_tmp_2 = reconVar1[g - 1].re;
    y_im_tmp = reconVar2[g - 1].im;
    y_im_tmp_0 = reconVar2[g - 1].re;
    y[g - 1].re = ((y_im_tmp_2 * temp2_re - y_im_tmp_1 * temp2_im) + (y_im_tmp_0
      * temp_re - y_im_tmp * -temp_im)) * 0.5F;
    y[g - 1].im = ((y_im_tmp_1 * temp2_re + y_im_tmp_2 * temp2_im) + (y_im_tmp *
      temp_re + y_im_tmp_0 * -temp_im)) * 0.5F;
    y[g + 63].re = ((y_im_tmp_0 * temp2_re - y_im_tmp * temp2_im) + (y_im_tmp_2 *
      temp_re - y_im_tmp_1 * -temp_im)) * 0.5F;
    y[g + 63].im = ((y_im_tmp * temp2_re + y_im_tmp_0 * temp2_im) + (y_im_tmp_1 *
      temp_re + y_im_tmp_2 * -temp_im)) * 0.5F;
  }

  temp_im = y[32].im;
  y_im_tmp = y[32].re * 0.0F;
  y_im_tmp_0 = y[32].im * 0.0F;
  y_im_tmp_1 = y[32].re * 2.0F;
  y_im_tmp_2 = -y[32].im * 0.0F;
  y[32].re = ((y_im_tmp - y_im_tmp_0) + (y_im_tmp_1 - y_im_tmp_2)) * 0.5F;
  y[32].im = ((-y[32].im * 2.0F + y_im_tmp) + (y_im_tmp + y_im_tmp_0)) * 0.5F;
  y[96].re = ((y_im_tmp_1 - y_im_tmp_0) + (y_im_tmp - y_im_tmp_2)) * 0.5F;
  y[96].im = ((temp_im * 2.0F + y_im_tmp) + (y_im_tmp + y_im_tmp_2)) * 0.5F;
}

real32_T rt_hypotf_snf(real32_T u0, real32_T u1)
{
  real32_T a;
  real32_T b;
  real32_T y;
  a = fabsf(u0);
  b = fabsf(u1);
  if (a < b) {
    a /= b;
    y = sqrtf(a * a + 1.0F) * b;
  } else if (a > b) {
    b /= a;
    y = sqrtf(b * b + 1.0F) * a;
  } else if (rtIsNaNF(b)) {
    y = (rtNaNF);
  } else {
    y = a * 1.4142135F;
  }

  return y;
}

/* Model step function for TID0 */
void DevkitBench_step0(void)           /* Sample time: [0.001s, 0.0s] */
{
  int32_T k;
  real32_T deriv;
  real32_T k_0;
  real32_T rtb_gainOut_o;
  uint32_T rtb_compareHz_d_idx_0;
  uint32_T rtb_compareHz_d_idx_1;
  uint32_T rtb_pwmHz_i_idx_0;
  uint32_T rtb_pwmHz_i_idx_1;
  uint32_T rtb_pwmHz_i_idx_2;
  uint32_T rtb_pwmHz_i_idx_3;
  uint32_T rtb_workload_d;
  uint16_T rtb_pwm_h_idx_0;
  uint16_T rtb_pwm_h_idx_1;
  uint16_T rtb_pwm_h_idx_2;
  uint16_T rtb_pwm_h_idx_3;
  uint8_T bb;
  uint8_T heldMode;
  uint8_T rtb_gpio_f;
  uint8_T rtb_mode_i;
  boolean_T okPwm;

  /* Update the flag to indicate when data transfers from
   *  Sample time: [0.001s, 0.0s] to Sample time: [0.005s, 0.0s]  */
  (DevkitBench_M->Timing.RateInteraction.TID0_1)++;
  if ((DevkitBench_M->Timing.RateInteraction.TID0_1) > 4) {
    DevkitBench_M->Timing.RateInteraction.TID0_1 = 0;
  }

  /* Update the flag to indicate when data transfers from
   *  Sample time: [0.001s, 0.0s] to Sample time: [0.01s, 0.0s]  */
  (DevkitBench_M->Timing.RateInteraction.TID0_2)++;
  if ((DevkitBench_M->Timing.RateInteraction.TID0_2) > 9) {
    DevkitBench_M->Timing.RateInteraction.TID0_2 = 0;
  }

  /* Update the flag to indicate when data transfers from
   *  Sample time: [0.001s, 0.0s] to Sample time: [0.1s, 0.0s]  */
  (DevkitBench_M->Timing.RateInteraction.TID0_4)++;
  if ((DevkitBench_M->Timing.RateInteraction.TID0_4) > 99) {
    DevkitBench_M->Timing.RateInteraction.TID0_4 = 0;
  }

  /* MATLAB Function: '<S2>/Clamp' incorporates:
   *  DataStoreRead: '<S2>/CompareHz'
   *  DataStoreRead: '<S2>/Gain'
   *  DataStoreRead: '<S2>/GpioOut'
   *  DataStoreRead: '<S2>/Pwm'
   *  DataStoreRead: '<S2>/PwmHz'
   *  DataStoreRead: '<S2>/RgbMode'
   *  DataStoreRead: '<S2>/Workload'
   */
  rtb_mode_i = DevkitBench_DW.lastMode_o;
  rtb_pwm_h_idx_0 = DevkitBench_DW.lastPwm_c[0];
  rtb_pwmHz_i_idx_0 = DevkitBench_DW.lastPwmHz_f[0];
  rtb_pwm_h_idx_1 = DevkitBench_DW.lastPwm_c[1];
  rtb_pwmHz_i_idx_1 = DevkitBench_DW.lastPwmHz_f[1];
  rtb_pwm_h_idx_2 = DevkitBench_DW.lastPwm_c[2];
  rtb_pwmHz_i_idx_2 = DevkitBench_DW.lastPwmHz_f[2];
  rtb_pwm_h_idx_3 = DevkitBench_DW.lastPwm_c[3];
  rtb_pwmHz_i_idx_3 = DevkitBench_DW.lastPwmHz_f[3];
  rtb_gpio_f = DevkitBench_DW.lastGpio_k;
  rtb_gainOut_o = DevkitBench_DW.lastGain_e;
  rtb_workload_d = DevkitBench_DW.lastWorkload_j;
  rtb_compareHz_d_idx_0 = DevkitBench_DW.lastCompare_l[0];
  rtb_compareHz_d_idx_1 = DevkitBench_DW.lastCompare_l[1];
  if (rgb_mode <= 2) {
    rtb_mode_i = rgb_mode;
    DevkitBench_DW.lastMode_o = rgb_mode;
  }

  if ((pwm[3] <= 1000) && ((pwm[2] <= 1000) && ((pwm[1] <= 1000) && (pwm[0] <=
         1000)))) {
    rtb_pwm_h_idx_0 = pwm[0];
    rtb_pwm_h_idx_1 = pwm[1];
    rtb_pwm_h_idx_2 = pwm[2];
    rtb_pwm_h_idx_3 = pwm[3];
    DevkitBench_DW.lastPwm_c[0] = pwm[0];
    DevkitBench_DW.lastPwm_c[1] = pwm[1];
    DevkitBench_DW.lastPwm_c[2] = pwm[2];
    DevkitBench_DW.lastPwm_c[3] = pwm[3];
  }

  okPwm = true;
  for (k = 0; k < 4; k++) {
    if ((pwm_hz[k] < 1U) || (pwm_hz[k] > 20000U)) {
      okPwm = false;
    }
  }

  if (okPwm) {
    rtb_pwmHz_i_idx_0 = pwm_hz[0];
    rtb_pwmHz_i_idx_1 = pwm_hz[1];
    rtb_pwmHz_i_idx_2 = pwm_hz[2];
    rtb_pwmHz_i_idx_3 = pwm_hz[3];
    DevkitBench_DW.lastPwmHz_f[0] = pwm_hz[0];
    DevkitBench_DW.lastPwmHz_f[1] = pwm_hz[1];
    DevkitBench_DW.lastPwmHz_f[2] = pwm_hz[2];
    DevkitBench_DW.lastPwmHz_f[3] = pwm_hz[3];
  }

  if (gpio_out <= 15) {
    rtb_gpio_f = gpio_out;
    DevkitBench_DW.lastGpio_k = gpio_out;
  }

  if (!rtIsInfF(gain) && !rtIsNaNF(gain) && ((gain >= 0.0F) && (gain <= 10.0F)))
  {
    rtb_gainOut_o = gain;
    DevkitBench_DW.lastGain_e = gain;
  }

  if (workload <= 256U) {
    rtb_workload_d = workload;
    DevkitBench_DW.lastWorkload_j = workload;
  }

  okPwm = true;
  for (k = 0; k < 2; k++) {
    if ((compare_hz[k] < 1U) || (compare_hz[k] > 20000U)) {
      okPwm = false;
    }
  }

  if (okPwm) {
    rtb_compareHz_d_idx_0 = compare_hz[0];
    rtb_compareHz_d_idx_1 = compare_hz[1];
    DevkitBench_DW.lastCompare_l[0] = compare_hz[0];
    DevkitBench_DW.lastCompare_l[1] = compare_hz[1];
  }

  /* End of MATLAB Function: '<S2>/Clamp' */

  /* DataStoreWrite: '<S2>/DSW_compare_hz' */
  compare_hz[0] = rtb_compareHz_d_idx_0;
  compare_hz[1] = rtb_compareHz_d_idx_1;

  /* DataStoreWrite: '<S2>/DSW_gain' */
  gain = rtb_gainOut_o;

  /* DataStoreWrite: '<S2>/DSW_gpio_out' */
  gpio_out = rtb_gpio_f;

  /* DataStoreWrite: '<S2>/DSW_pwm' */
  pwm[0] = rtb_pwm_h_idx_0;
  pwm[1] = rtb_pwm_h_idx_1;
  pwm[2] = rtb_pwm_h_idx_2;
  pwm[3] = rtb_pwm_h_idx_3;

  /* DataStoreWrite: '<S2>/DSW_pwm_hz' */
  pwm_hz[0] = rtb_pwmHz_i_idx_0;
  pwm_hz[1] = rtb_pwmHz_i_idx_1;
  pwm_hz[2] = rtb_pwmHz_i_idx_2;
  pwm_hz[3] = rtb_pwmHz_i_idx_3;

  /* DataStoreWrite: '<S2>/DSW_rgb_mode' */
  rgb_mode = rtb_mode_i;

  /* DataStoreWrite: '<S2>/DSW_workload' */
  workload = rtb_workload_d;

  /* Outputs for Atomic SubSystem: '<Root>/Adc1ms' */
  /* S-Function (sfun_dk5744p_adc_read): '<S1>/AdcExt0' */
  /* DK-0006 ADC Single Conversion */
  dk_blk_adc_read_step((uint8_t)0U, (uint8_t)1U, (uint16_t *)
                       &DevkitBench_B.AdcExt0_o1, (uint8_t *)
                       &DevkitBench_B.AdcExt0_o2);

  /* S-Function (sfun_dk5744p_adc_read): '<S1>/AdcExt1' */
  /* DK-0006 ADC Single Conversion */
  dk_blk_adc_read_step((uint8_t)0U, (uint8_t)14U, (uint16_t *)
                       &DevkitBench_B.AdcExt1_o1, (uint8_t *)
                       &DevkitBench_B.AdcExt1_o2);

  /* S-Function (sfun_dk5744p_potentiometer): '<S1>/Pot' */
  /* DK-0005 Board Potentiometer */
  dk_blk_potentiometer_step((uint16_t *)&DevkitBench_B.Pot_o1, (uint8_t *)
    &DevkitBench_B.Pot_o2);

  /* MATLAB Function: '<S1>/PackAdc' */
  pot_raw = DevkitBench_B.Pot_o1;
  adc_ext[0] = DevkitBench_B.AdcExt0_o1;
  adc_ext[1] = DevkitBench_B.AdcExt1_o1;
  rtb_gainOut_o = (real32_T)DevkitBench_B.Pot_o1 / 4095.0F;
  if (rtb_gainOut_o > 1.0F) {
    rtb_gainOut_o = 1.0F;
  }

  /* End of Outputs for SubSystem: '<Root>/Adc1ms' */

  /* Outputs for Atomic SubSystem: '<Root>/Control10ms' */
  /* RateTransition generated from: '<Root>/Control10ms' incorporates:
   *  RateTransition generated from: '<S3>/RgbGpio'
   */
  if (DevkitBench_M->Timing.RateInteraction.TID0_2 == 1) {
    /* RateTransition generated from: '<Root>/Control10ms' */
    DevkitBench_B.TmpRTBAtControl10msInport2 =
      DevkitBench_DW.TmpRTBAtControl10msInport2_Buff;

    /* RateTransition generated from: '<S3>/RgbGpio' */
    DevkitBench_B.mode = DevkitBench_DW.mode_Buffer0;

    /* RateTransition generated from: '<S3>/RgbGpio' */
    DevkitBench_B.r = DevkitBench_DW.r_Buffer0;

    /* RateTransition generated from: '<S3>/RgbGpio' */
    DevkitBench_B.g = DevkitBench_DW.g_Buffer0;

    /* RateTransition generated from: '<S3>/RgbGpio' */
    DevkitBench_B.b = DevkitBench_DW.b_Buffer0;

    /* RateTransition generated from: '<S3>/RgbGpio' */
    DevkitBench_B.TmpRTBAtRgbGpioInport7 =
      DevkitBench_DW.TmpRTBAtRgbGpioInport7_Buffer0;

    /* RateTransition generated from: '<S3>/RgbGpio' */
    DevkitBench_B.TmpRTBAtRgbGpioInport8 =
      DevkitBench_DW.TmpRTBAtRgbGpioInport8_Buffer0;

    /* RateTransition generated from: '<S3>/RgbGpio' */
    DevkitBench_B.TmpRTBAtRgbGpioInport9 =
      DevkitBench_DW.TmpRTBAtRgbGpioInport9_Buffer0;

    /* RateTransition generated from: '<S3>/RgbGpio' */
    DevkitBench_B.TmpRTBAtRgbGpioInport10 =
      DevkitBench_DW.TmpRTBAtRgbGpioInport10_Buffer0;

    /* RateTransition generated from: '<S3>/RgbGpio' */
    DevkitBench_B.TmpRTBAtRgbGpioInport11 =
      DevkitBench_DW.TmpRTBAtRgbGpioInport11_Buffer0;

    /* RateTransition generated from: '<S3>/RgbGpio' */
    DevkitBench_B.TmpRTBAtRgbGpioInport12 =
      DevkitBench_DW.TmpRTBAtRgbGpioInport12_Buffer0;

    /* RateTransition generated from: '<S3>/RgbGpio' */
    DevkitBench_B.gpio = DevkitBench_DW.gpio_Buffer0;
  }

  /* End of RateTransition generated from: '<Root>/Control10ms' */

  /* MATLAB Function: '<S3>/Kalman' incorporates:
   *  MATLAB Function: '<S1>/PackAdc'
   */
  DevkitBench_DW.p += 0.0001F;
  k_0 = DevkitBench_DW.p / (DevkitBench_DW.p + 0.01F);

  /* Outputs for Atomic SubSystem: '<Root>/Adc1ms' */
  DevkitBench_DW.x += (rtb_gainOut_o - DevkitBench_DW.x) * k_0;

  /* End of Outputs for SubSystem: '<Root>/Adc1ms' */
  DevkitBench_DW.p *= 1.0F - k_0;

  /* MATLAB Function: '<S3>/RgbGpio' incorporates:
   *  MATLAB Function: '<S1>/PackAdc'
   */
  heldMode = DevkitBench_B.mode;
  rtb_mode_i = DevkitBench_B.r;
  rtb_gpio_f = DevkitBench_B.g;
  bb = DevkitBench_B.b;
  if (DevkitBench_B.TmpRTBAtRgbGpioInport7) {
    if (DevkitBench_DW.db1 < 3) {
      rtb_pwmHz_i_idx_0 = DevkitBench_DW.db1 + 1U;
      if (DevkitBench_DW.db1 + 1U > 255U) {
        rtb_pwmHz_i_idx_0 = 255U;
      }

      DevkitBench_DW.db1 = (uint8_T)rtb_pwmHz_i_idx_0;
    }
  } else {
    DevkitBench_DW.db1 = 0U;
  }

  if (DevkitBench_B.TmpRTBAtRgbGpioInport8) {
    if (DevkitBench_DW.db2 < 3) {
      rtb_pwmHz_i_idx_0 = DevkitBench_DW.db2 + 1U;
      if (DevkitBench_DW.db2 + 1U > 255U) {
        rtb_pwmHz_i_idx_0 = 255U;
      }

      DevkitBench_DW.db2 = (uint8_T)rtb_pwmHz_i_idx_0;
    }
  } else {
    DevkitBench_DW.db2 = 0U;
  }

  if (DevkitBench_DW.db1 == 3) {
    rtb_pwmHz_i_idx_0 = DevkitBench_B.mode + 1U;
    if (DevkitBench_B.mode + 1U > 255U) {
      rtb_pwmHz_i_idx_0 = 255U;
    }

    heldMode = (uint8_T)rtb_pwmHz_i_idx_0;
    if ((uint8_T)rtb_pwmHz_i_idx_0 > 2) {
      heldMode = 0U;
    }

    DevkitBench_DW.db1 = 0U;
  }

  if (DevkitBench_DW.db2 == 3) {
    heldMode = 0U;
    DevkitBench_DW.db2 = 0U;
  }

  if (heldMode == 1) {
    /* Outputs for Atomic SubSystem: '<Root>/Adc1ms' */
    rtb_mode_i = (uint8_T)roundf(rtb_gainOut_o * 255.0F);

    /* End of Outputs for SubSystem: '<Root>/Adc1ms' */
    rtb_gpio_f = 0U;

    /* Outputs for Atomic SubSystem: '<Root>/Adc1ms' */
    bb = (uint8_T)roundf((1.0F - rtb_gainOut_o) * 255.0F);

    /* End of Outputs for SubSystem: '<Root>/Adc1ms' */
  } else if (heldMode == 2) {
    rtb_mode_i = 0U;
    rtb_gpio_f = DevkitBench_B.TmpRTBAtControl10msInport2;
    bb = 0U;
  }

  rtb_pwmHz_i_idx_0 = DevkitBench_DW.step + 1U;
  if (DevkitBench_DW.step + 1U > 255U) {
    rtb_pwmHz_i_idx_0 = 255U;
  }

  DevkitBench_DW.step = (uint8_T)rtb_pwmHz_i_idx_0;
  if (DevkitBench_DW.step >= 16) {
    DevkitBench_DW.step = 0U;
  }

  if (DevkitBench_DW.step > 15) {
    heldMode = MAX_uint8_T;
  } else {
    heldMode = (uint8_T)(DevkitBench_DW.step << 4);
  }

  gpio_in = (uint8_T)((((DevkitBench_B.TmpRTBAtRgbGpioInport10 << 1) +
                        DevkitBench_B.TmpRTBAtRgbGpioInport9) +
                       (DevkitBench_B.TmpRTBAtRgbGpioInport11 << 2)) +
                      (DevkitBench_B.TmpRTBAtRgbGpioInport12 << 3));

  /* RateTransition generated from: '<S3>/RgbGpio' incorporates:
   *  MATLAB Function: '<S3>/RgbGpio'
   */
  if (DevkitBench_M->Timing.RateInteraction.TID0_2 == 1) {
    DevkitBench_DW.TmpRTBAtRgbGpioOutport1_Buffer = (rtb_mode_i > heldMode);

    /* RateTransition generated from: '<S3>/RgbGpio' incorporates:
     *  MATLAB Function: '<S3>/RgbGpio'
     */
    DevkitBench_DW.TmpRTBAtRgbGpioOutport2_Buffer = (rtb_gpio_f > heldMode);

    /* RateTransition generated from: '<S3>/RgbGpio' incorporates:
     *  MATLAB Function: '<S3>/RgbGpio'
     */
    DevkitBench_DW.TmpRTBAtRgbGpioOutport3_Buffer = (bb > heldMode);

    /* RateTransition generated from: '<S3>/RgbGpio' incorporates:
     *  MATLAB Function: '<S3>/RgbGpio'
     */
    DevkitBench_DW.TmpRTBAtRgbGpioOutport5_Buffer = ((DevkitBench_B.gpio & 1U)
      != 0U);

    /* RateTransition generated from: '<S3>/RgbGpio' incorporates:
     *  MATLAB Function: '<S3>/RgbGpio'
     */
    DevkitBench_DW.TmpRTBAtRgbGpioOutport6_Buffer = ((DevkitBench_B.gpio & 2U)
      != 0U);

    /* RateTransition generated from: '<S3>/RgbGpio' incorporates:
     *  MATLAB Function: '<S3>/RgbGpio'
     */
    DevkitBench_DW.TmpRTBAtRgbGpioOutport7_Buffer = ((DevkitBench_B.gpio & 4U)
      != 0U);

    /* RateTransition generated from: '<S3>/RgbGpio' incorporates:
     *  MATLAB Function: '<S3>/RgbGpio'
     */
    DevkitBench_DW.TmpRTBAtRgbGpioOutport8_Buffer = ((DevkitBench_B.gpio & 8U)
      != 0U);
  }

  /* End of RateTransition generated from: '<S3>/RgbGpio' */
  /* End of Outputs for SubSystem: '<Root>/Control10ms' */

  /* Outputs for Atomic SubSystem: '<Root>/Fast5ms' */
  /* RateTransition generated from: '<S5>/IirPid' */
  if (DevkitBench_M->Timing.RateInteraction.TID0_1 == 1) {
    /* RateTransition generated from: '<S5>/IirPid' */
    DevkitBench_B.TmpRTBAtIirPidInport2 =
      DevkitBench_DW.TmpRTBAtIirPidInport2_Buffer0;
  }

  /* End of RateTransition generated from: '<S5>/IirPid' */

  /* Outputs for Atomic SubSystem: '<Root>/Adc1ms' */
  /* MATLAB Function: '<S5>/IirPid' incorporates:
   *  MATLAB Function: '<S1>/PackAdc'
   */
  k_0 = (0.2F * rtb_gainOut_o + 0.3F * DevkitBench_DW.z1) + 0.1F *
    DevkitBench_DW.z2;

  /* End of Outputs for SubSystem: '<Root>/Adc1ms' */
  DevkitBench_DW.z2 = DevkitBench_DW.z1;
  DevkitBench_DW.z1 = k_0;
  DevkitBench_DW.integ += k_0 * 0.005F;
  deriv = (k_0 - DevkitBench_DW.prev) / 0.005F;
  DevkitBench_DW.prev = k_0;
  algorithm_out = ((0.8F * k_0 + 0.1F * DevkitBench_DW.integ) + 0.01F * deriv) *
    DevkitBench_B.TmpRTBAtIirPidInport2;
  if (rtIsInfF(algorithm_out) || rtIsNaNF(algorithm_out)) {
    algorithm_out = 0.0F;
  }

  /* End of MATLAB Function: '<S5>/IirPid' */
  /* End of Outputs for SubSystem: '<Root>/Fast5ms' */

  /* RateTransition generated from: '<Root>/Slow100ms' incorporates:
   *  MATLAB Function: '<S1>/PackAdc'
   */
  if (DevkitBench_M->Timing.RateInteraction.TID0_4 == 1) {
    /* Outputs for Atomic SubSystem: '<Root>/Adc1ms' */
    DevkitBench_DW.normPot_Buffer = rtb_gainOut_o;

    /* End of Outputs for SubSystem: '<Root>/Adc1ms' */
  }

  /* End of RateTransition generated from: '<Root>/Slow100ms' */

  /* Logic: '<Root>/TraceAdcToggle' incorporates:
   *  UnitDelay: '<Root>/TraceAdcState'
   */
  DevkitBench_B.TraceAdcToggle = !DevkitBench_DW.TraceAdcState_DSTATE;

  /* S-Function (sfun_dk5744p_digital_output): '<Root>/TraceAdc' */
  /* DK-0001 SIUL2 Digital Output */
  dk_blk_digital_output_step((uint16_t)84U, (uint8_t)0U, (uint8_t)
    DevkitBench_B.TraceAdcToggle, (uint8_t *)&DevkitBench_B.TraceAdc);

  /* S-Function (sfun_dk5744p_xcp_can): '<Root>/XcpCan' */
  /* DK-0027 XCP Server on CAN */
  dk_blk_xcp_can_step((uint8_t)0U, (uint32_t)1365U, (uint32_t)1366U, (uint8_t)0U,
                      (uint16_t)8U, (uint16_t)256U, "DevkitBench");

  /* Update for UnitDelay: '<Root>/TraceAdcState' */
  DevkitBench_DW.TraceAdcState_DSTATE = DevkitBench_B.TraceAdcToggle;
}

/* Model step function for TID1 */
void DevkitBench_step1(void)           /* Sample time: [0.005s, 0.0s] */
{
  real32_T rtb_Gain_n;

  /* Outputs for Atomic SubSystem: '<Root>/Fast5ms' */
  /* DataStoreRead: '<S5>/Gain' */
  rtb_Gain_n = gain;

  /* RateTransition generated from: '<S5>/IirPid' */
  DevkitBench_DW.TmpRTBAtIirPidInport2_Buffer0 = rtb_Gain_n;

  /* End of Outputs for SubSystem: '<Root>/Fast5ms' */
}

/* Model step function for TID2 */
void DevkitBench_step2(void)           /* Sample time: [0.01s, 0.0s] */
{
  int32_T k;
  real32_T rtb_gainOut;
  uint32_T rtb_compareHz_idx_0;
  uint32_T rtb_compareHz_idx_1;
  uint32_T rtb_pwmHz_idx_0;
  uint32_T rtb_pwmHz_idx_1;
  uint32_T rtb_pwmHz_idx_2;
  uint32_T rtb_pwmHz_idx_3;
  uint32_T rtb_workload;
  uint16_T rtb_pwm_idx_0;
  uint16_T rtb_pwm_idx_1;
  uint16_T rtb_pwm_idx_2;
  uint16_T rtb_pwm_idx_3;
  uint8_T rtb_b;
  uint8_T rtb_g;
  uint8_T rtb_gpio;
  uint8_T rtb_mode;
  uint8_T rtb_r;
  boolean_T okPwm;

  /* Outputs for Atomic SubSystem: '<Root>/Control10ms' */
  /* MATLAB Function: '<S3>/Clamp' incorporates:
   *  DataStoreRead: '<S3>/CompareHz'
   *  DataStoreRead: '<S3>/Gain'
   *  DataStoreRead: '<S3>/GpioOut'
   *  DataStoreRead: '<S3>/Pwm'
   *  DataStoreRead: '<S3>/PwmHz'
   *  DataStoreRead: '<S3>/RgbB'
   *  DataStoreRead: '<S3>/RgbG'
   *  DataStoreRead: '<S3>/RgbMode'
   *  DataStoreRead: '<S3>/RgbR'
   *  DataStoreRead: '<S3>/Workload'
   */
  rtb_mode = DevkitBench_DW.lastMode;
  rtb_pwm_idx_0 = DevkitBench_DW.lastPwm[0];
  rtb_pwmHz_idx_0 = DevkitBench_DW.lastPwmHz[0];
  rtb_pwm_idx_1 = DevkitBench_DW.lastPwm[1];
  rtb_pwmHz_idx_1 = DevkitBench_DW.lastPwmHz[1];
  rtb_pwm_idx_2 = DevkitBench_DW.lastPwm[2];
  rtb_pwmHz_idx_2 = DevkitBench_DW.lastPwmHz[2];
  rtb_pwm_idx_3 = DevkitBench_DW.lastPwm[3];
  rtb_pwmHz_idx_3 = DevkitBench_DW.lastPwmHz[3];
  rtb_gpio = DevkitBench_DW.lastGpio;
  rtb_gainOut = DevkitBench_DW.lastGain;
  rtb_workload = DevkitBench_DW.lastWorkload;
  rtb_compareHz_idx_0 = DevkitBench_DW.lastCompare[0];
  rtb_compareHz_idx_1 = DevkitBench_DW.lastCompare[1];
  if (rgb_mode <= 2) {
    rtb_mode = rgb_mode;
    DevkitBench_DW.lastMode = rgb_mode;
  }

  rtb_r = rgb_r;
  rtb_g = rgb_g;
  rtb_b = rgb_b;
  if ((pwm[3] <= 1000) && ((pwm[2] <= 1000) && ((pwm[1] <= 1000) && (pwm[0] <=
         1000)))) {
    rtb_pwm_idx_0 = pwm[0];
    rtb_pwm_idx_1 = pwm[1];
    rtb_pwm_idx_2 = pwm[2];
    rtb_pwm_idx_3 = pwm[3];
    DevkitBench_DW.lastPwm[0] = pwm[0];
    DevkitBench_DW.lastPwm[1] = pwm[1];
    DevkitBench_DW.lastPwm[2] = pwm[2];
    DevkitBench_DW.lastPwm[3] = pwm[3];
  }

  okPwm = true;
  for (k = 0; k < 4; k++) {
    if ((pwm_hz[k] < 1U) || (pwm_hz[k] > 20000U)) {
      okPwm = false;
    }
  }

  if (okPwm) {
    rtb_pwmHz_idx_0 = pwm_hz[0];
    rtb_pwmHz_idx_1 = pwm_hz[1];
    rtb_pwmHz_idx_2 = pwm_hz[2];
    rtb_pwmHz_idx_3 = pwm_hz[3];
    DevkitBench_DW.lastPwmHz[0] = pwm_hz[0];
    DevkitBench_DW.lastPwmHz[1] = pwm_hz[1];
    DevkitBench_DW.lastPwmHz[2] = pwm_hz[2];
    DevkitBench_DW.lastPwmHz[3] = pwm_hz[3];
  }

  if (gpio_out <= 15) {
    rtb_gpio = gpio_out;
    DevkitBench_DW.lastGpio = gpio_out;
  }

  if (!rtIsInfF(gain) && !rtIsNaNF(gain) && ((gain >= 0.0F) && (gain <= 10.0F)))
  {
    rtb_gainOut = gain;
    DevkitBench_DW.lastGain = gain;
  }

  if (workload <= 256U) {
    rtb_workload = workload;
    DevkitBench_DW.lastWorkload = workload;
  }

  okPwm = true;
  for (k = 0; k < 2; k++) {
    if ((compare_hz[k] < 1U) || (compare_hz[k] > 20000U)) {
      okPwm = false;
    }
  }

  if (okPwm) {
    rtb_compareHz_idx_0 = compare_hz[0];
    rtb_compareHz_idx_1 = compare_hz[1];
    DevkitBench_DW.lastCompare[0] = compare_hz[0];
    DevkitBench_DW.lastCompare[1] = compare_hz[1];
  }

  /* End of MATLAB Function: '<S3>/Clamp' */

  /* DataStoreWrite: '<S3>/DSW_compare_hz' */
  compare_hz[0] = rtb_compareHz_idx_0;
  compare_hz[1] = rtb_compareHz_idx_1;

  /* DataStoreWrite: '<S3>/DSW_gain' */
  gain = rtb_gainOut;

  /* DataStoreWrite: '<S3>/DSW_gpio_out' */
  gpio_out = rtb_gpio;

  /* DataStoreWrite: '<S3>/DSW_pwm' */
  pwm[0] = rtb_pwm_idx_0;
  pwm[1] = rtb_pwm_idx_1;
  pwm[2] = rtb_pwm_idx_2;
  pwm[3] = rtb_pwm_idx_3;

  /* DataStoreWrite: '<S3>/DSW_pwm_hz' */
  pwm_hz[0] = rtb_pwmHz_idx_0;
  pwm_hz[1] = rtb_pwmHz_idx_1;
  pwm_hz[2] = rtb_pwmHz_idx_2;
  pwm_hz[3] = rtb_pwmHz_idx_3;

  /* DataStoreWrite: '<S3>/DSW_rgb_b' */
  rgb_b = rtb_b;

  /* DataStoreWrite: '<S3>/DSW_rgb_g' */
  rgb_g = rtb_g;

  /* DataStoreWrite: '<S3>/DSW_rgb_mode' */
  rgb_mode = rtb_mode;

  /* DataStoreWrite: '<S3>/DSW_rgb_r' */
  rgb_r = rtb_r;

  /* DataStoreWrite: '<S3>/DSW_workload' */
  workload = rtb_workload;

  /* MATLAB Function: '<S3>/Duty0' */
  DevkitBench_B.duty_i = (real32_T)rtb_pwm_idx_0 / 1000.0F;
  DevkitBench_B.hz_e = rtb_pwmHz_idx_0;

  /* MATLAB Function: '<S3>/Duty1' */
  DevkitBench_B.duty_e = (real32_T)rtb_pwm_idx_1 / 1000.0F;
  DevkitBench_B.hz_i = rtb_pwmHz_idx_1;

  /* MATLAB Function: '<S3>/Duty2' */
  DevkitBench_B.duty_d = (real32_T)rtb_pwm_idx_2 / 1000.0F;
  DevkitBench_B.hz_a = rtb_pwmHz_idx_2;

  /* MATLAB Function: '<S3>/Duty3' */
  DevkitBench_B.duty = (real32_T)rtb_pwm_idx_3 / 1000.0F;
  DevkitBench_B.hz = rtb_pwmHz_idx_3;

  /* S-Function (sfun_dk5744p_digital_input): '<S3>/GpioIn0' */
  /* DK-0002 SIUL2 Digital Input */
  dk_blk_digital_input_step((uint16_t)71U, (uint8_t)0U, (uint8_t *)
    &DevkitBench_B.GpioIn0_o1, (uint8_t *)&DevkitBench_B.GpioIn0_o2);

  /* S-Function (sfun_dk5744p_digital_input): '<S3>/GpioIn1' */
  /* DK-0002 SIUL2 Digital Input */
  dk_blk_digital_input_step((uint16_t)64U, (uint8_t)0U, (uint8_t *)
    &DevkitBench_B.GpioIn1_o1, (uint8_t *)&DevkitBench_B.GpioIn1_o2);

  /* S-Function (sfun_dk5744p_digital_input): '<S3>/GpioIn2' */
  /* DK-0002 SIUL2 Digital Input */
  dk_blk_digital_input_step((uint16_t)70U, (uint8_t)0U, (uint8_t *)
    &DevkitBench_B.GpioIn2_o1, (uint8_t *)&DevkitBench_B.GpioIn2_o2);

  /* S-Function (sfun_dk5744p_digital_input): '<S3>/GpioIn3' */
  /* DK-0002 SIUL2 Digital Input */
  dk_blk_digital_input_step((uint16_t)66U, (uint8_t)0U, (uint8_t *)
    &DevkitBench_B.GpioIn3_o1, (uint8_t *)&DevkitBench_B.GpioIn3_o2);

  /* RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_B.TmpRTBAtRgbGpioOutport5 =
    DevkitBench_DW.TmpRTBAtRgbGpioOutport5_Buffer;

  /* S-Function (sfun_dk5744p_digital_output): '<S3>/GpioOut0' */
  /* DK-0001 SIUL2 Digital Output */
  dk_blk_digital_output_step((uint16_t)53U, (uint8_t)0U, (uint8_t)
    DevkitBench_B.TmpRTBAtRgbGpioOutport5, (uint8_t *)&DevkitBench_B.GpioOut0);

  /* RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_B.TmpRTBAtRgbGpioOutport6 =
    DevkitBench_DW.TmpRTBAtRgbGpioOutport6_Buffer;

  /* S-Function (sfun_dk5744p_digital_output): '<S3>/GpioOut1' */
  /* DK-0001 SIUL2 Digital Output */
  dk_blk_digital_output_step((uint16_t)54U, (uint8_t)0U, (uint8_t)
    DevkitBench_B.TmpRTBAtRgbGpioOutport6, (uint8_t *)&DevkitBench_B.GpioOut1);

  /* RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_B.TmpRTBAtRgbGpioOutport7 =
    DevkitBench_DW.TmpRTBAtRgbGpioOutport7_Buffer;

  /* S-Function (sfun_dk5744p_digital_output): '<S3>/GpioOut2' */
  /* DK-0001 SIUL2 Digital Output */
  dk_blk_digital_output_step((uint16_t)55U, (uint8_t)0U, (uint8_t)
    DevkitBench_B.TmpRTBAtRgbGpioOutport7, (uint8_t *)&DevkitBench_B.GpioOut2);

  /* RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_B.TmpRTBAtRgbGpioOutport8 =
    DevkitBench_DW.TmpRTBAtRgbGpioOutport8_Buffer;

  /* S-Function (sfun_dk5744p_digital_output): '<S3>/GpioOut3' */
  /* DK-0001 SIUL2 Digital Output */
  dk_blk_digital_output_step((uint16_t)56U, (uint8_t)0U, (uint8_t)
    DevkitBench_B.TmpRTBAtRgbGpioOutport8, (uint8_t *)&DevkitBench_B.GpioOut3);

  /* MATLAB Function: '<S3>/Healthy' */
  DevkitBench_B.kick = (rtb_mode <= 2);

  /* RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_B.TmpRTBAtRgbGpioOutport3 =
    DevkitBench_DW.TmpRTBAtRgbGpioOutport3_Buffer;

  /* S-Function (sfun_dk5744p_rgb_led): '<S3>/LedB' */
  /* DK-0003 Board RGB LED Channel */
  dk_blk_rgb_led_step((uint8_t)2U, (uint8_t)
                      DevkitBench_B.TmpRTBAtRgbGpioOutport3, (uint8_t *)
                      &DevkitBench_B.LedB);

  /* RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_B.TmpRTBAtRgbGpioOutport2 =
    DevkitBench_DW.TmpRTBAtRgbGpioOutport2_Buffer;

  /* S-Function (sfun_dk5744p_rgb_led): '<S3>/LedG' */
  /* DK-0003 Board RGB LED Channel */
  dk_blk_rgb_led_step((uint8_t)1U, (uint8_t)
                      DevkitBench_B.TmpRTBAtRgbGpioOutport2, (uint8_t *)
                      &DevkitBench_B.LedG);

  /* RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_B.TmpRTBAtRgbGpioOutport1 =
    DevkitBench_DW.TmpRTBAtRgbGpioOutport1_Buffer;

  /* S-Function (sfun_dk5744p_rgb_led): '<S3>/LedR' */
  /* DK-0003 Board RGB LED Channel */
  dk_blk_rgb_led_step((uint8_t)0U, (uint8_t)
                      DevkitBench_B.TmpRTBAtRgbGpioOutport1, (uint8_t *)
                      &DevkitBench_B.LedR);

  /* S-Function (sfun_dk5744p_flexpwm_output): '<S3>/Pwm0' */
  /* DK-0015 FlexPWM Output */
  dk_blk_flexpwm_output_step((uint8_t)0U, (uint8_t)0U, (uint8_t)0U, (uint16_t)
    58U, (uint32_t)1000U, (float)DevkitBench_B.duty_i, (uint32_t)
    DevkitBench_B.hz_e, (uint8_t *)&DevkitBench_B.Pwm0);

  /* S-Function (sfun_dk5744p_flexpwm_output): '<S3>/Pwm1' */
  /* DK-0015 FlexPWM Output */
  dk_blk_flexpwm_output_step((uint8_t)0U, (uint8_t)1U, (uint8_t)0U, (uint16_t)
    39U, (uint32_t)2000U, (float)DevkitBench_B.duty_e, (uint32_t)
    DevkitBench_B.hz_i, (uint8_t *)&DevkitBench_B.Pwm1);

  /* S-Function (sfun_dk5744p_flexpwm_output): '<S3>/Pwm2' */
  /* DK-0015 FlexPWM Output */
  dk_blk_flexpwm_output_step((uint8_t)0U, (uint8_t)2U, (uint8_t)0U, (uint16_t)
    99U, (uint32_t)3000U, (float)DevkitBench_B.duty_d, (uint32_t)
    DevkitBench_B.hz_a, (uint8_t *)&DevkitBench_B.Pwm2);

  /* S-Function (sfun_dk5744p_flexpwm_output): '<S3>/Pwm3' */
  /* DK-0015 FlexPWM Output */
  dk_blk_flexpwm_output_step((uint8_t)0U, (uint8_t)3U, (uint8_t)0U, (uint16_t)
    102U, (uint32_t)4000U, (float)DevkitBench_B.duty, (uint32_t)DevkitBench_B.hz,
    (uint8_t *)&DevkitBench_B.Pwm3);

  /* S-Function (sfun_dk5744p_user_switch): '<S3>/Sw1' */
  /* DK-0004 Board User Switch */
  dk_blk_user_switch_step((uint8_t)0U, (uint8_t *)&DevkitBench_B.Sw1_o1,
    (uint8_t *)&DevkitBench_B.Sw1_o2);

  /* S-Function (sfun_dk5744p_user_switch): '<S3>/Sw2' */
  /* DK-0004 Board User Switch */
  dk_blk_user_switch_step((uint8_t)1U, (uint8_t *)&DevkitBench_B.Sw2_o1,
    (uint8_t *)&DevkitBench_B.Sw2_o2);

  /* RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_DW.TmpRTBAtRgbGpioInport10_Buffer0 = DevkitBench_B.GpioIn1_o1;

  /* RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_DW.TmpRTBAtRgbGpioInport11_Buffer0 = DevkitBench_B.GpioIn2_o1;

  /* RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_DW.TmpRTBAtRgbGpioInport12_Buffer0 = DevkitBench_B.GpioIn3_o1;

  /* RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_DW.TmpRTBAtRgbGpioInport7_Buffer0 = DevkitBench_B.Sw1_o1;

  /* RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_DW.TmpRTBAtRgbGpioInport8_Buffer0 = DevkitBench_B.Sw2_o1;

  /* RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_DW.TmpRTBAtRgbGpioInport9_Buffer0 = DevkitBench_B.GpioIn0_o1;

  /* S-Function (sfun_dk5744p_watchdog): '<S3>/Watchdog' */
  /* DK-0024 SWT Watchdog */
  dk_blk_watchdog_step((uint32_t)100U, (uint8_t)DevkitBench_B.kick, (uint8_t *)
                       &DevkitBench_B.Watchdog);

  /* RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_DW.b_Buffer0 = rtb_b;

  /* RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_DW.g_Buffer0 = rtb_g;

  /* RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_DW.gpio_Buffer0 = rtb_gpio;

  /* RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_DW.mode_Buffer0 = rtb_mode;

  /* RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_DW.r_Buffer0 = rtb_r;

  /* End of Outputs for SubSystem: '<Root>/Control10ms' */

  /* Constant: '<Root>/HbZero' */
  rtb_mode = DevkitBench_P.HbZero_Value;

  /* RateTransition generated from: '<Root>/Control10ms' */
  DevkitBench_DW.TmpRTBAtControl10msInport2_Buff = rtb_mode;

  /* Logic: '<Root>/TraceControlToggle' incorporates:
   *  UnitDelay: '<Root>/TraceControlState'
   */
  DevkitBench_B.TraceControlToggle = !DevkitBench_DW.TraceControlState_DSTATE;

  /* S-Function (sfun_dk5744p_digital_output): '<Root>/TraceControl' */
  /* DK-0001 SIUL2 Digital Output */
  dk_blk_digital_output_step((uint16_t)85U, (uint8_t)0U, (uint8_t)
    DevkitBench_B.TraceControlToggle, (uint8_t *)&DevkitBench_B.TraceControl);

  /* Logic: '<Root>/TraceXcpToggle' incorporates:
   *  UnitDelay: '<Root>/TraceXcpState'
   */
  DevkitBench_B.TraceXcpToggle = !DevkitBench_DW.TraceXcpState_DSTATE;

  /* S-Function (sfun_dk5744p_digital_output): '<Root>/TraceXcp' */
  /* DK-0001 SIUL2 Digital Output */
  dk_blk_digital_output_step((uint16_t)87U, (uint8_t)0U, (uint8_t)
    DevkitBench_B.TraceXcpToggle, (uint8_t *)&DevkitBench_B.TraceXcp);

  /* Update for UnitDelay: '<Root>/TraceControlState' */
  DevkitBench_DW.TraceControlState_DSTATE = DevkitBench_B.TraceControlToggle;

  /* Update for UnitDelay: '<Root>/TraceXcpState' */
  DevkitBench_DW.TraceXcpState_DSTATE = DevkitBench_B.TraceXcpToggle;
}

/* Model step function for TID3 */
void DevkitBench_step3(void)           /* Sample time: [0.02s, 0.0s] */
{
  int32_T i;
  uint32_T qY;
  uint32_T x;
  static const uint8_T tmp[8] = { 85U, 170U, 1U, 2U, 3U, 4U, 5U, 6U };

  /* S-Function (sfun_dk5744p_can_receive): '<S6>/Can1Rx' */
  /* DK-0010 FlexCAN Receive */
  dk_blk_can_receive_step((uint8_t)1U, (uint32_t)513U, (uint8_t)0U, (uint32_t)
    2047U, (uint8_t *)&DevkitBench_B.Can1Rx_o1[0], (uint8_t *)
    &DevkitBench_B.Can1Rx_o2, (uint8_t *)&DevkitBench_B.Can1Rx_o3, (uint8_t *)
    &DevkitBench_B.Can1Rx_o4);

  /* MATLAB Function: '<S6>/Can1Count' */
  if (DevkitBench_B.Can1Rx_o3) {
    qY = DevkitBench_DW.c_o + 1U;
    if (DevkitBench_DW.c_o + 1U < DevkitBench_DW.c_o) {
      qY = MAX_uint32_T;
    }

    DevkitBench_DW.c_o = qY;
  }

  can1_rx_count = DevkitBench_DW.c_o;

  /* End of MATLAB Function: '<S6>/Can1Count' */

  /* MATLAB Function: '<S6>/Can1Pack' */
  for (i = 0; i < 8; i++) {
    DevkitBench_B.d_h[i] = (uint8_T)((uint32_T)i + 1U);
  }

  /* End of MATLAB Function: '<S6>/Can1Pack' */

  /* S-Function (sfun_dk5744p_can_transmit): '<S6>/Can1Tx' */
  /* DK-0009 FlexCAN Transmit */
  dk_blk_can_transmit_step((uint8_t)1U, (uint32_t)512U, (uint8_t)0U, (uint8_t)8U,
    (const uint8_t *)&DevkitBench_B.d_h[0], (uint8_t *)&DevkitBench_B.Can1Tx);

  /* S-Function (sfun_dk5744p_etimer_capture): '<S6>/Cap0' */
  /* DK-0016 eTimer Capture */
  dk_blk_etimer_capture_step((uint8_t)0U, (uint8_t)0U, (uint32_t *)
    &DevkitBench_B.Cap0_o1, (uint8_t *)&DevkitBench_B.Cap0_o2, (uint8_t *)
    &DevkitBench_B.Cap0_o3);

  /* S-Function (sfun_dk5744p_etimer_capture): '<S6>/Cap1' */
  /* DK-0016 eTimer Capture */
  dk_blk_etimer_capture_step((uint8_t)0U, (uint8_t)1U, (uint32_t *)
    &DevkitBench_B.Cap1_o1, (uint8_t *)&DevkitBench_B.Cap1_o2, (uint8_t *)
    &DevkitBench_B.Cap1_o3);

  /* MATLAB Function: '<S6>/CaptureHz' */
  capture_hz[0] = 0U;
  capture_hz[1] = 0U;
  if (DevkitBench_B.Cap0_o1 > 0U) {
    if (DevkitBench_B.Cap0_o1 == 0U) {
      capture_hz[0] = MAX_uint32_T;
    } else {
      if (DevkitBench_B.Cap0_o1 == 0U) {
        qY = MAX_uint32_T;

        /* Divide by zero handler */
      } else {
        qY = 5000000U / DevkitBench_B.Cap0_o1;
      }

      capture_hz[0] = qY;
      x = 5000000U - qY * DevkitBench_B.Cap0_o1;
      if ((x > 0U) && (x >= (DevkitBench_B.Cap0_o1 >> 1U) +
                       (DevkitBench_B.Cap0_o1 & 1U))) {
        capture_hz[0] = qY + 1U;
      }
    }
  }

  if (DevkitBench_B.Cap1_o1 > 0U) {
    if (DevkitBench_B.Cap1_o1 == 0U) {
      capture_hz[1] = MAX_uint32_T;
    } else {
      if (DevkitBench_B.Cap1_o1 == 0U) {
        qY = MAX_uint32_T;

        /* Divide by zero handler */
      } else {
        qY = 5000000U / DevkitBench_B.Cap1_o1;
      }

      capture_hz[1] = qY;
      x = 5000000U - qY * DevkitBench_B.Cap1_o1;
      if ((x > 0U) && (x >= (DevkitBench_B.Cap1_o1 >> 1U) +
                       (DevkitBench_B.Cap1_o1 & 1U))) {
        capture_hz[1] = qY + 1U;
      }
    }
  }

  capture_permille[0] = 0U;
  capture_permille[1] = 0U;

  /* End of MATLAB Function: '<S6>/CaptureHz' */

  /* S-Function (sfun_dk5744p_etimer_pwm): '<S6>/Compare0' incorporates:
   *  Constant: '<S6>/DutyHalf'
   */
  /* DK-0031 eTimer PWM Output */
  dk_blk_etimer_pwm_step((uint8_t)28U, (uint32_t)100U, (uint8_t)0U, (float)
    DevkitBench_P.DutyHalf_Value, (uint8_t *)&DevkitBench_B.Compare0);

  /* S-Function (sfun_dk5744p_etimer_pwm): '<S6>/Compare1' incorporates:
   *  Constant: '<S6>/DutyHalf'
   */
  /* DK-0031 eTimer PWM Output */
  dk_blk_etimer_pwm_step((uint8_t)29U, (uint32_t)200U, (uint8_t)0U, (float)
    DevkitBench_P.DutyHalf_Value, (uint8_t *)&DevkitBench_B.Compare1);

  /* S-Function (sfun_dk5744p_uart_receive): '<S6>/UartRx' */
  /* DK-0012 LINFlexD UART Receive */
  dk_blk_uart_receive_step((uint8_t)1U, (uint8_t *)&DevkitBench_B.UartRx_o1[0],
    (uint8_t *)&DevkitBench_B.UartRx_o2, (uint8_t *)&DevkitBench_B.UartRx_o3);

  /* MATLAB Function: '<S6>/UartCount' */
  qY = DevkitBench_DW.c + DevkitBench_B.UartRx_o2;
  if (qY < DevkitBench_DW.c) {
    qY = MAX_uint32_T;
  }

  DevkitBench_DW.c = qY;
  uart_rx_count = DevkitBench_DW.c;

  /* End of MATLAB Function: '<S6>/UartCount' */

  /* MATLAB Function: '<S6>/UartPack' */
  for (i = 0; i < 8; i++) {
    DevkitBench_B.d[i] = tmp[i];
  }

  DevkitBench_B.n = 8U;

  /* End of MATLAB Function: '<S6>/UartPack' */

  /* S-Function (sfun_dk5744p_uart_transmit): '<S6>/UartTx' */
  /* DK-0011 LINFlexD UART Transmit */
  dk_blk_uart_transmit_step((uint8_t)1U, (const uint8_t *)&DevkitBench_B.d[0],
    (uint8_t)DevkitBench_B.n, (uint8_t *)&DevkitBench_B.UartTx_o1, (uint8_t *)
    &DevkitBench_B.UartTx_o2);
}

/* Model step function for TID4 */
void DevkitBench_step4(void)           /* Sample time: [0.1s, 0.0s] */
{
  creal32_T spec[128];
  int32_T a_tmp;
  int32_T i;
  int32_T i_0;
  int32_T i_1;
  int32_T j;
  int32_T k;
  int32_T tmp;
  int32_T tmp_0;
  real32_T a[64];
  real32_T a_0[64];
  real32_T acc;
  real32_T df;
  real32_T x;
  uint32_T n;
  uint32_T us;
  int8_T b_I[64];
  static const int8_T b_b[64] = { 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0,
    0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0,
    0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1 };

  /* Outputs for Atomic SubSystem: '<Root>/Slow100ms' */
  /* MATLAB Function: '<S7>/SlowAlg' incorporates:
   *  DataStoreRead: '<S7>/Workload'
   *  RateTransition generated from: '<Root>/Slow100ms'
   */
  DevkitBench_DW.buf[(int32_T)DevkitBench_DW.idx - 1] =
    DevkitBench_DW.normPot_Buffer;
  n = DevkitBench_DW.idx + 1U;
  if (DevkitBench_DW.idx + 1U < DevkitBench_DW.idx) {
    n = MAX_uint32_T;
  }

  DevkitBench_DW.idx = n;
  if (DevkitBench_DW.idx > 128U) {
    DevkitBench_DW.idx = 1U;
  }

  n = workload;
  if (workload > 256U) {
    n = 256U;
  }

  acc = 0.0F;
  if (n > 0U) {
    FFTImplementationCallback_doHal(DevkitBench_DW.buf, 0, spec);
    acc = rt_hypotf_snf(spec[0].re, spec[0].im);
    memset(&b_I[0], 0, sizeof(int8_T) << 6U);
    for (i = 0; i < 8; i++) {
      b_I[i + (i << 3)] = 1;
    }

    for (j = 0; j < 64; j++) {
      a[j] = b_I[j];
    }

    i = (int32_T)n;
    for (k = 0; k < i; k++) {
      for (j = 0; j < 8; j++) {
        for (i_0 = 0; i_0 < 8; i_0++) {
          a_0[i_0 + (j << 3)] = 0.0F;
        }

        for (i_0 = 0; i_0 < 8; i_0++) {
          tmp_0 = j << 3;
          tmp = b_b[tmp_0 + i_0];
          for (i_1 = 0; i_1 < 8; i_1++) {
            a_tmp = tmp_0 + i_1;
            a_0[a_tmp] += a[(i_0 << 3) + i_1] * (real32_T)tmp;
          }
        }
      }

      memcpy(&a[0], &a_0[0], sizeof(real32_T) << 6U);
    }

    x = 1.0F;
    i = (int32_T)n;
    for (k = 0; k < i; k++) {
      df = 2.0F * x;
      if (fabsf(df) > 1.0E-6F) {
        x -= (x * x - (DevkitBench_DW.normPot_Buffer + 0.1F)) / df;
      }
    }

    i = (int32_T)n;
    for (k = 0; k < i; k++) {
      df = DevkitBench_DW.buf[0];
      for (j = 0; j < 12000; j++) {
        acc += ((real32_T)j + 1.0F) * 1.0E-7F;
        df += 1.0E-12F;
      }

      DevkitBench_DW.buf[0] = df;
    }

    acc = (acc + a[0]) + x;
  }

  slow_acc = acc;
  if (rtIsInfF(acc) || rtIsNaNF(acc)) {
    slow_acc = 0.0F;
  }

  /* End of MATLAB Function: '<S7>/SlowAlg' */

  /* S-Function (sfun_dk5744p_stm_counter): '<S7>/Stm' */
  /* DK-0008 STM Free-running Counter */
  dk_blk_stm_counter_step((uint32_t *)&DevkitBench_B.Stm_o1, (uint8_t *)
    &DevkitBench_B.Stm_o2);

  /* MATLAB Function: '<S7>/SlowMiss' */
  if (!DevkitBench_DW.last_not_empty) {
    DevkitBench_DW.last = DevkitBench_B.Stm_o1;
    DevkitBench_DW.last_not_empty = true;
  }

  n = DevkitBench_B.Stm_o1 - DevkitBench_DW.last;
  if (n > DevkitBench_B.Stm_o1) {
    n = 0U;
  }

  DevkitBench_DW.last = DevkitBench_B.Stm_o1;
  if (n > 4400000U) {
    n = DevkitBench_DW.nMiss + 1U;
    if (DevkitBench_DW.nMiss + 1U < DevkitBench_DW.nMiss) {
      n = MAX_uint32_T;
    }

    DevkitBench_DW.nMiss = n;
  }

  slow_overruns = DevkitBench_DW.nMiss;

  /* End of MATLAB Function: '<S7>/SlowMiss' */

  /* MATLAB Function: '<S7>/Heartbeat' */
  heartbeat = DevkitBench_DW.c_p;
  DevkitBench_B.data[0] = DevkitBench_DW.c_p;
  DevkitBench_B.data[1] = 0U;
  DevkitBench_B.data[2] = 0U;
  DevkitBench_B.data[3] = 0U;
  DevkitBench_B.data[4] = 0U;
  DevkitBench_B.data[5] = 0U;
  DevkitBench_B.data[6] = 0U;
  DevkitBench_B.data[7] = 0U;
  if (DevkitBench_DW.c_p == 255) {
    DevkitBench_DW.c_p = 0U;
  } else {
    DevkitBench_DW.c_p++;
  }

  /* End of MATLAB Function: '<S7>/Heartbeat' */

  /* S-Function (sfun_dk5744p_can_transmit): '<S7>/HbTx' */
  /* DK-0009 FlexCAN Transmit */
  dk_blk_can_transmit_step((uint8_t)0U, (uint32_t)256U, (uint8_t)0U, (uint8_t)1U,
    (const uint8_t *)&DevkitBench_B.data[0], (uint8_t *)&DevkitBench_B.HbTx);

  /* End of Outputs for SubSystem: '<Root>/Slow100ms' */

  /* Outputs for Atomic SubSystem: '<Root>/Diag1000ms' */
  /* MATLAB Function: '<S4>/Timing' */
  n = DevkitBench_B.Stm_o1 - DevkitBench_DW.last_l;
  if (n > DevkitBench_B.Stm_o1) {
    n = 0U;
  }

  DevkitBench_DW.last_l = DevkitBench_B.Stm_o1;
  us = DevkitBench_DW.slowN + 1U;
  if (DevkitBench_DW.slowN + 1U < DevkitBench_DW.slowN) {
    us = MAX_uint32_T;
  }

  DevkitBench_DW.slowN = us;
  if (n > DevkitBench_DW.slowMax) {
    DevkitBench_DW.slowMax = n;
  }

  slow_ticks = DevkitBench_DW.slowN;
  slow_max_ticks = DevkitBench_DW.slowMax;
  for (i = 0; i < 6; i++) {
    task_response_us[i] = 0U;
    task_max_us[i] = 0U;
    task_deadline_miss[i] = 0U;
    task_jitter_us[i] = 0;
    task_cpu_utilization[i] = 0.0F;
    task_stack_high_water[i] = 0U;
  }

  us = n / 40U;
  if (n - us * 40U >= 20U) {
    us++;
  }

  task_response_us[5] = us;
  us = DevkitBench_DW.slowMax / 40U;
  if (DevkitBench_DW.slowMax - us * 40U >= 20U) {
    us++;
  }

  task_max_us[5] = us;
  task_deadline_miss[5] = DevkitBench_DW.missN;
  task_cpu_utilization[5] = 100.0F * (real32_T)n / 4.0E+7F;

  /* End of MATLAB Function: '<S4>/Timing' */
  /* End of Outputs for SubSystem: '<Root>/Diag1000ms' */

  /* Logic: '<Root>/TraceSlowToggle' incorporates:
   *  UnitDelay: '<Root>/TraceSlowState'
   */
  DevkitBench_B.TraceSlowToggle = !DevkitBench_DW.TraceSlowState_DSTATE;

  /* S-Function (sfun_dk5744p_digital_output): '<Root>/TraceSlow' */
  /* DK-0001 SIUL2 Digital Output */
  dk_blk_digital_output_step((uint16_t)86U, (uint8_t)0U, (uint8_t)
    DevkitBench_B.TraceSlowToggle, (uint8_t *)&DevkitBench_B.TraceSlow);

  /* Update for UnitDelay: '<Root>/TraceSlowState' */
  DevkitBench_DW.TraceSlowState_DSTATE = DevkitBench_B.TraceSlowToggle;
}

/* Model step function for TID5 */
void DevkitBench_step5(void)           /* Sample time: [1.0s, 0.0s] */
{
  /* Outputs for Atomic SubSystem: '<Root>/Diag1000ms' */

  /* S-Function (sfun_dk5744p_pit_counter): '<S4>/Pit' */
  /* DK-0007 PIT Channel Counter */
  dk_blk_pit_counter_step((uint8_t)1U, (uint32_t)40000000U, (uint32_t *)
    &DevkitBench_B.Pit_o1, (uint8_t *)&DevkitBench_B.Pit_o2);

  /* S-Function (sfun_dk5744p_reset_cause): '<S4>/ResetCause' */
  /* DK-0023 Reset Cause */
  dk_blk_reset_cause_step((uint32_t *)&DevkitBench_B.ResetCause_o1, (uint8_t *)
    &DevkitBench_B.ResetCause_o2);

  /* End of Outputs for SubSystem: '<Root>/Diag1000ms' */
}

/* Model initialize function */
void DevkitBench_initialize(void)
{
  /* Registration code */

  /* initialize real-time model */
  (void) memset((void *)DevkitBench_M, 0,
                sizeof(RT_MODEL_DevkitBench_T));

  /* Set task counter limit used by the static main program */
  (DevkitBench_M)->Timing.TaskCounters.cLimit[0] = 1;
  (DevkitBench_M)->Timing.TaskCounters.cLimit[1] = 5;
  (DevkitBench_M)->Timing.TaskCounters.cLimit[2] = 10;
  (DevkitBench_M)->Timing.TaskCounters.cLimit[3] = 20;
  (DevkitBench_M)->Timing.TaskCounters.cLimit[4] = 100;
  (DevkitBench_M)->Timing.TaskCounters.cLimit[5] = 1000;

  /* block I/O */
  (void) memset(((void *) &DevkitBench_B), 0,
                sizeof(B_DevkitBench_T));

  /* exported global signals */
  slow_overruns = 0U;
  uart_rx_count = 0U;
  capture_hz[0] = 0U;
  capture_hz[1] = 0U;
  capture_permille[0] = 0U;
  capture_permille[1] = 0U;
  can1_rx_count = 0U;
  slow_ticks = 0U;
  slow_max_ticks = 0U;

  {
    int32_T i;
    for (i = 0; i < 6; i++) {
      task_response_us[i] = 0U;
    }
  }

  {
    int32_T i;
    for (i = 0; i < 6; i++) {
      task_max_us[i] = 0U;
    }
  }

  {
    int32_T i;
    for (i = 0; i < 6; i++) {
      task_deadline_miss[i] = 0U;
    }
  }

  {
    int32_T i;
    for (i = 0; i < 6; i++) {
      task_stack_high_water[i] = 0U;
    }
  }

  slow_acc = 0.0F;
  algorithm_out = 0.0F;

  {
    int32_T i;
    for (i = 0; i < 6; i++) {
      task_cpu_utilization[i] = 0.0F;
    }
  }

  {
    int32_T i;
    for (i = 0; i < 6; i++) {
      task_jitter_us[i] = 0;
    }
  }

  pot_raw = 0U;
  adc_ext[0] = 0U;
  adc_ext[1] = 0U;
  heartbeat = 0U;
  gpio_in = 0U;

  /* states (dwork) */
  (void) memset((void *)&DevkitBench_DW, 0,
                sizeof(DW_DevkitBench_T));

  /* exported global states */
  gain = 0.0F;
  (void) memset(&compare_hz, 0,
                2U*sizeof(uint32_T));
  (void) memset(&pwm_hz, 0,
                4U*sizeof(uint32_T));
  workload = 0U;
  (void) memset(&pwm, 0,
                4U*sizeof(uint16_T));
  gpio_out = 0U;
  rgb_b = 0U;
  rgb_g = 0U;
  rgb_mode = 0U;
  rgb_r = 0U;

  /* Start for Atomic SubSystem: '<Root>/Adc1ms' */

  /* Start for S-Function (sfun_dk5744p_adc_read): '<S1>/AdcExt0' */

  /* DK-0006 ADC Single Conversion: initialize before the first output (DP-010) */
  (void)dk_blk_adc_read_init((uint8_t)0U, (uint8_t)1U);

  /* Start for S-Function (sfun_dk5744p_adc_read): '<S1>/AdcExt1' */

  /* DK-0006 ADC Single Conversion: initialize before the first output (DP-010) */
  (void)dk_blk_adc_read_init((uint8_t)0U, (uint8_t)14U);

  /* Start for S-Function (sfun_dk5744p_potentiometer): '<S1>/Pot' */

  /* DK-0005 Board Potentiometer: initialize before the first output (DP-010) */
  (void)dk_blk_potentiometer_init();

  /* End of Start for SubSystem: '<Root>/Adc1ms' */

  /* Start for RateTransition generated from: '<Root>/Control10ms' */
  DevkitBench_B.TmpRTBAtControl10msInport2 =
    DevkitBench_P.TmpRTBAtControl10msInport2_Init;

  /* Start for Atomic SubSystem: '<Root>/Control10ms' */
  /* Start for RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_B.mode = DevkitBench_P.mode_InitialCondition;

  /* Start for RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_B.r = DevkitBench_P.r_InitialCondition;

  /* Start for RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_B.g = DevkitBench_P.g_InitialCondition;

  /* Start for RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_B.b = DevkitBench_P.b_InitialCondition;

  /* Start for RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_B.TmpRTBAtRgbGpioInport7 =
    DevkitBench_P.TmpRTBAtRgbGpioInport7_InitialC;

  /* Start for RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_B.TmpRTBAtRgbGpioInport8 =
    DevkitBench_P.TmpRTBAtRgbGpioInport8_InitialC;

  /* Start for RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_B.TmpRTBAtRgbGpioInport9 =
    DevkitBench_P.TmpRTBAtRgbGpioInport9_InitialC;

  /* Start for RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_B.TmpRTBAtRgbGpioInport10 =
    DevkitBench_P.TmpRTBAtRgbGpioInport10_Initial;

  /* Start for RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_B.TmpRTBAtRgbGpioInport11 =
    DevkitBench_P.TmpRTBAtRgbGpioInport11_Initial;

  /* Start for RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_B.TmpRTBAtRgbGpioInport12 =
    DevkitBench_P.TmpRTBAtRgbGpioInport12_Initial;

  /* Start for RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_B.gpio = DevkitBench_P.gpio_InitialCondition;

  /* Start for S-Function (sfun_dk5744p_digital_input): '<S3>/GpioIn0' */

  /* DK-0002 SIUL2 Digital Input: initialize before the first output (DP-010) */
  (void)dk_blk_digital_input_init((uint16_t)71U, (uint8_t)0U);

  /* Start for S-Function (sfun_dk5744p_digital_input): '<S3>/GpioIn1' */

  /* DK-0002 SIUL2 Digital Input: initialize before the first output (DP-010) */
  (void)dk_blk_digital_input_init((uint16_t)64U, (uint8_t)0U);

  /* Start for S-Function (sfun_dk5744p_digital_input): '<S3>/GpioIn2' */

  /* DK-0002 SIUL2 Digital Input: initialize before the first output (DP-010) */
  (void)dk_blk_digital_input_init((uint16_t)70U, (uint8_t)0U);

  /* Start for S-Function (sfun_dk5744p_digital_input): '<S3>/GpioIn3' */

  /* DK-0002 SIUL2 Digital Input: initialize before the first output (DP-010) */
  (void)dk_blk_digital_input_init((uint16_t)66U, (uint8_t)0U);

  /* Start for S-Function (sfun_dk5744p_digital_output): '<S3>/GpioOut0' */

  /* DK-0001 SIUL2 Digital Output: initialize before the first output (DP-010) */
  (void)dk_blk_digital_output_init((uint16_t)53U, (uint8_t)0U);

  /* Start for S-Function (sfun_dk5744p_digital_output): '<S3>/GpioOut1' */

  /* DK-0001 SIUL2 Digital Output: initialize before the first output (DP-010) */
  (void)dk_blk_digital_output_init((uint16_t)54U, (uint8_t)0U);

  /* Start for S-Function (sfun_dk5744p_digital_output): '<S3>/GpioOut2' */

  /* DK-0001 SIUL2 Digital Output: initialize before the first output (DP-010) */
  (void)dk_blk_digital_output_init((uint16_t)55U, (uint8_t)0U);

  /* Start for S-Function (sfun_dk5744p_digital_output): '<S3>/GpioOut3' */

  /* DK-0001 SIUL2 Digital Output: initialize before the first output (DP-010) */
  (void)dk_blk_digital_output_init((uint16_t)56U, (uint8_t)0U);

  /* Start for S-Function (sfun_dk5744p_rgb_led): '<S3>/LedB' */

  /* DK-0003 Board RGB LED Channel: initialize before the first output (DP-010) */
  (void)dk_blk_rgb_led_init((uint8_t)2U);

  /* Start for S-Function (sfun_dk5744p_rgb_led): '<S3>/LedG' */

  /* DK-0003 Board RGB LED Channel: initialize before the first output (DP-010) */
  (void)dk_blk_rgb_led_init((uint8_t)1U);

  /* Start for S-Function (sfun_dk5744p_rgb_led): '<S3>/LedR' */

  /* DK-0003 Board RGB LED Channel: initialize before the first output (DP-010) */
  (void)dk_blk_rgb_led_init((uint8_t)0U);

  /* Start for S-Function (sfun_dk5744p_flexpwm_output): '<S3>/Pwm0' */

  /* DK-0015 FlexPWM Output: initialize before the first output (DP-010) */
  (void)dk_blk_flexpwm_output_init((uint8_t)0U, (uint8_t)0U, (uint8_t)0U,
    (uint16_t)58U, (uint32_t)1000U);

  /* Start for S-Function (sfun_dk5744p_flexpwm_output): '<S3>/Pwm1' */

  /* DK-0015 FlexPWM Output: initialize before the first output (DP-010) */
  (void)dk_blk_flexpwm_output_init((uint8_t)0U, (uint8_t)1U, (uint8_t)0U,
    (uint16_t)39U, (uint32_t)2000U);

  /* Start for S-Function (sfun_dk5744p_flexpwm_output): '<S3>/Pwm2' */

  /* DK-0015 FlexPWM Output: initialize before the first output (DP-010) */
  (void)dk_blk_flexpwm_output_init((uint8_t)0U, (uint8_t)2U, (uint8_t)0U,
    (uint16_t)99U, (uint32_t)3000U);

  /* Start for S-Function (sfun_dk5744p_flexpwm_output): '<S3>/Pwm3' */

  /* DK-0015 FlexPWM Output: initialize before the first output (DP-010) */
  (void)dk_blk_flexpwm_output_init((uint8_t)0U, (uint8_t)3U, (uint8_t)0U,
    (uint16_t)102U, (uint32_t)4000U);

  /* Start for S-Function (sfun_dk5744p_user_switch): '<S3>/Sw1' */

  /* DK-0004 Board User Switch: initialize before the first output (DP-010) */
  (void)dk_blk_user_switch_init((uint8_t)0U);

  /* Start for S-Function (sfun_dk5744p_user_switch): '<S3>/Sw2' */

  /* DK-0004 Board User Switch: initialize before the first output (DP-010) */
  (void)dk_blk_user_switch_init((uint8_t)1U);

  /* Start for S-Function (sfun_dk5744p_watchdog): '<S3>/Watchdog' */

  /* DK-0024 SWT Watchdog: initialize before the first output (DP-010) */
  (void)dk_blk_watchdog_init((uint32_t)100U);

  /* End of Start for SubSystem: '<Root>/Control10ms' */

  /* Start for Atomic SubSystem: '<Root>/Fast5ms' */
  /* Start for RateTransition generated from: '<S5>/IirPid' */
  DevkitBench_B.TmpRTBAtIirPidInport2 =
    DevkitBench_P.TmpRTBAtIirPidInport2_InitialCo;

  /* End of Start for SubSystem: '<Root>/Fast5ms' */

  /* Start for S-Function (sfun_dk5744p_digital_output): '<Root>/TraceAdc' */

  /* DK-0001 SIUL2 Digital Output: initialize before the first output (DP-010) */
  (void)dk_blk_digital_output_init((uint16_t)84U, (uint8_t)0U);

  /* Start for DataStoreMemory: '<Root>/DSM_compare_hz' */
  compare_hz[0] = DevkitBench_P.DSM_compare_hz_InitialValue[0];
  compare_hz[1] = DevkitBench_P.DSM_compare_hz_InitialValue[1];

  /* Start for DataStoreMemory: '<Root>/DSM_gain' */
  gain = DevkitBench_P.DSM_gain_InitialValue;

  /* Start for DataStoreMemory: '<Root>/DSM_gpio_out' */
  gpio_out = DevkitBench_P.DSM_gpio_out_InitialValue;

  /* Start for DataStoreMemory: '<Root>/DSM_pwm' */
  pwm[0] = DevkitBench_P.DSM_pwm_InitialValue[0];
  pwm[1] = DevkitBench_P.DSM_pwm_InitialValue[1];
  pwm[2] = DevkitBench_P.DSM_pwm_InitialValue[2];
  pwm[3] = DevkitBench_P.DSM_pwm_InitialValue[3];

  /* Start for DataStoreMemory: '<Root>/DSM_pwm_hz' */
  pwm_hz[0] = DevkitBench_P.DSM_pwm_hz_InitialValue[0];
  pwm_hz[1] = DevkitBench_P.DSM_pwm_hz_InitialValue[1];
  pwm_hz[2] = DevkitBench_P.DSM_pwm_hz_InitialValue[2];
  pwm_hz[3] = DevkitBench_P.DSM_pwm_hz_InitialValue[3];

  /* Start for DataStoreMemory: '<Root>/DSM_rgb_b' */
  rgb_b = DevkitBench_P.DSM_rgb_b_InitialValue;

  /* Start for DataStoreMemory: '<Root>/DSM_rgb_g' */
  rgb_g = DevkitBench_P.DSM_rgb_g_InitialValue;

  /* Start for DataStoreMemory: '<Root>/DSM_rgb_mode' */
  rgb_mode = DevkitBench_P.DSM_rgb_mode_InitialValue;

  /* Start for DataStoreMemory: '<Root>/DSM_rgb_r' */
  rgb_r = DevkitBench_P.DSM_rgb_r_InitialValue;

  /* Start for DataStoreMemory: '<Root>/DSM_workload' */
  workload = DevkitBench_P.DSM_workload_InitialValue;

  /* Start for S-Function (sfun_dk5744p_xcp_can): '<Root>/XcpCan' */

  /* DK-0027 XCP Server on CAN: initialize before the first output (DP-010) */
  (void)dk_blk_xcp_can_init((uint8_t)0U, (uint32_t)1365U, (uint32_t)1366U,
    (uint8_t)0U, (uint16_t)8U, (uint16_t)256U, "DevkitBench");

  /* Start for S-Function (sfun_dk5744p_digital_output): '<Root>/TraceControl' */

  /* DK-0001 SIUL2 Digital Output: initialize before the first output (DP-010) */
  (void)dk_blk_digital_output_init((uint16_t)85U, (uint8_t)0U);

  /* Start for S-Function (sfun_dk5744p_digital_output): '<Root>/TraceXcp' */

  /* DK-0001 SIUL2 Digital Output: initialize before the first output (DP-010) */
  (void)dk_blk_digital_output_init((uint16_t)87U, (uint8_t)0U);

  /* Start for S-Function (sfun_dk5744p_can_receive): '<S6>/Can1Rx' */

  /* DK-0010 FlexCAN Receive: initialize before the first output (DP-010) */
  (void)dk_blk_can_receive_init((uint8_t)1U, (uint32_t)513U, (uint8_t)0U,
    (uint32_t)2047U);

  /* Start for S-Function (sfun_dk5744p_can_transmit): '<S6>/Can1Tx' */

  /* DK-0009 FlexCAN Transmit: initialize before the first output (DP-010) */
  (void)dk_blk_can_transmit_init((uint8_t)1U, (uint32_t)512U, (uint8_t)0U,
    (uint8_t)8U);

  /* Start for S-Function (sfun_dk5744p_etimer_capture): '<S6>/Cap0' */

  /* DK-0016 eTimer Capture: initialize before the first output (DP-010) */
  (void)dk_blk_etimer_capture_init((uint8_t)0U, (uint8_t)0U);

  /* Start for S-Function (sfun_dk5744p_etimer_capture): '<S6>/Cap1' */

  /* DK-0016 eTimer Capture: initialize before the first output (DP-010) */
  (void)dk_blk_etimer_capture_init((uint8_t)0U, (uint8_t)1U);

  /* Start for S-Function (sfun_dk5744p_etimer_pwm): '<S6>/Compare0' incorporates:
   *  Constant: '<S6>/DutyHalf'
   */

  /* DK-0031 eTimer PWM Output: initialize before the first output (DP-010) */
  (void)dk_blk_etimer_pwm_init((uint8_t)28U, (uint32_t)100U, (uint8_t)0U);

  /* Start for S-Function (sfun_dk5744p_etimer_pwm): '<S6>/Compare1' incorporates:
   *  Constant: '<S6>/DutyHalf'
   */

  /* DK-0031 eTimer PWM Output: initialize before the first output (DP-010) */
  (void)dk_blk_etimer_pwm_init((uint8_t)29U, (uint32_t)200U, (uint8_t)0U);

  /* Start for S-Function (sfun_dk5744p_uart_receive): '<S6>/UartRx' */

  /* DK-0012 LINFlexD UART Receive: initialize before the first output (DP-010) */
  (void)dk_blk_uart_receive_init((uint8_t)1U);

  /* Start for S-Function (sfun_dk5744p_uart_transmit): '<S6>/UartTx' */

  /* DK-0011 LINFlexD UART Transmit: initialize before the first output (DP-010) */
  (void)dk_blk_uart_transmit_init((uint8_t)1U);

  /* Start for Atomic SubSystem: '<Root>/Slow100ms' */

  /* Start for S-Function (sfun_dk5744p_stm_counter): '<S7>/Stm' */

  /* DK-0008 STM Free-running Counter: initialize before the first output (DP-010) */
  (void)dk_blk_stm_counter_init();

  /* Start for S-Function (sfun_dk5744p_can_transmit): '<S7>/HbTx' */

  /* DK-0009 FlexCAN Transmit: initialize before the first output (DP-010) */
  (void)dk_blk_can_transmit_init((uint8_t)0U, (uint32_t)256U, (uint8_t)0U,
    (uint8_t)1U);

  /* End of Start for SubSystem: '<Root>/Slow100ms' */

  /* Start for Atomic SubSystem: '<Root>/Diag1000ms' */

  /* Start for S-Function (sfun_dk5744p_pit_counter): '<S4>/Pit' */

  /* DK-0007 PIT Channel Counter: initialize before the first output (DP-010) */
  (void)dk_blk_pit_counter_init((uint8_t)1U, (uint32_t)40000000U);

  /* Start for S-Function (sfun_dk5744p_reset_cause): '<S4>/ResetCause' */

  /* DK-0023 Reset Cause: initialize before the first output (DP-010) */
  (void)dk_blk_reset_cause_init();

  /* End of Start for SubSystem: '<Root>/Diag1000ms' */

  /* Start for S-Function (sfun_dk5744p_digital_output): '<Root>/TraceSlow' */

  /* DK-0001 SIUL2 Digital Output: initialize before the first output (DP-010) */
  (void)dk_blk_digital_output_init((uint16_t)86U, (uint8_t)0U);

  /* InitializeConditions for RateTransition generated from: '<Root>/Control10ms' */
  DevkitBench_DW.TmpRTBAtControl10msInport2_Buff =
    DevkitBench_P.TmpRTBAtControl10msInport2_Init;

  /* InitializeConditions for UnitDelay: '<Root>/TraceAdcState' */
  DevkitBench_DW.TraceAdcState_DSTATE =
    DevkitBench_P.TraceAdcState_InitialCondition;

  /* InitializeConditions for UnitDelay: '<Root>/TraceControlState' */
  DevkitBench_DW.TraceControlState_DSTATE =
    DevkitBench_P.TraceControlState_InitialCondit;

  /* InitializeConditions for UnitDelay: '<Root>/TraceXcpState' */
  DevkitBench_DW.TraceXcpState_DSTATE =
    DevkitBench_P.TraceXcpState_InitialCondition;

  /* InitializeConditions for UnitDelay: '<Root>/TraceSlowState' */
  DevkitBench_DW.TraceSlowState_DSTATE =
    DevkitBench_P.TraceSlowState_InitialCondition;

  /* SystemInitialize for MATLAB Function: '<S2>/Clamp' */
  DevkitBench_DW.lastMode_o = 0U;
  DevkitBench_DW.lastPwm_c[0] = 100U;
  DevkitBench_DW.lastPwmHz_f[0] = 1000U;
  DevkitBench_DW.lastPwm_c[1] = 250U;
  DevkitBench_DW.lastPwmHz_f[1] = 2000U;
  DevkitBench_DW.lastPwm_c[2] = 500U;
  DevkitBench_DW.lastPwmHz_f[2] = 3000U;
  DevkitBench_DW.lastPwm_c[3] = 750U;
  DevkitBench_DW.lastPwmHz_f[3] = 4000U;
  DevkitBench_DW.lastGpio_k = 0U;
  DevkitBench_DW.lastGain_e = 1.0F;
  DevkitBench_DW.lastWorkload_j = 64U;
  DevkitBench_DW.lastCompare_l[0] = 100U;
  DevkitBench_DW.lastCompare_l[1] = 200U;

  /* SystemInitialize for Atomic SubSystem: '<Root>/Control10ms' */
  /* InitializeConditions for RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_DW.mode_Buffer0 = DevkitBench_P.mode_InitialCondition;

  /* InitializeConditions for RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_DW.r_Buffer0 = DevkitBench_P.r_InitialCondition;

  /* InitializeConditions for RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_DW.g_Buffer0 = DevkitBench_P.g_InitialCondition;

  /* InitializeConditions for RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_DW.b_Buffer0 = DevkitBench_P.b_InitialCondition;

  /* InitializeConditions for RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_DW.TmpRTBAtRgbGpioInport7_Buffer0 =
    DevkitBench_P.TmpRTBAtRgbGpioInport7_InitialC;

  /* InitializeConditions for RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_DW.TmpRTBAtRgbGpioInport8_Buffer0 =
    DevkitBench_P.TmpRTBAtRgbGpioInport8_InitialC;

  /* InitializeConditions for RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_DW.TmpRTBAtRgbGpioInport9_Buffer0 =
    DevkitBench_P.TmpRTBAtRgbGpioInport9_InitialC;

  /* InitializeConditions for RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_DW.TmpRTBAtRgbGpioInport10_Buffer0 =
    DevkitBench_P.TmpRTBAtRgbGpioInport10_Initial;

  /* InitializeConditions for RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_DW.TmpRTBAtRgbGpioInport11_Buffer0 =
    DevkitBench_P.TmpRTBAtRgbGpioInport11_Initial;

  /* InitializeConditions for RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_DW.TmpRTBAtRgbGpioInport12_Buffer0 =
    DevkitBench_P.TmpRTBAtRgbGpioInport12_Initial;

  /* InitializeConditions for RateTransition generated from: '<S3>/RgbGpio' */
  DevkitBench_DW.gpio_Buffer0 = DevkitBench_P.gpio_InitialCondition;

  /* SystemInitialize for MATLAB Function: '<S3>/Clamp' */
  DevkitBench_DW.lastMode = 0U;
  DevkitBench_DW.lastPwm[0] = 100U;
  DevkitBench_DW.lastPwmHz[0] = 1000U;
  DevkitBench_DW.lastPwm[1] = 250U;
  DevkitBench_DW.lastPwmHz[1] = 2000U;
  DevkitBench_DW.lastPwm[2] = 500U;
  DevkitBench_DW.lastPwmHz[2] = 3000U;
  DevkitBench_DW.lastPwm[3] = 750U;
  DevkitBench_DW.lastPwmHz[3] = 4000U;
  DevkitBench_DW.lastGpio = 0U;
  DevkitBench_DW.lastGain = 1.0F;
  DevkitBench_DW.lastWorkload = 64U;
  DevkitBench_DW.lastCompare[0] = 100U;
  DevkitBench_DW.lastCompare[1] = 200U;

  /* SystemInitialize for MATLAB Function: '<S3>/Kalman' */
  DevkitBench_DW.x = 0.0F;
  DevkitBench_DW.p = 1.0F;

  /* SystemInitialize for MATLAB Function: '<S3>/RgbGpio' */
  DevkitBench_DW.db1 = 0U;
  DevkitBench_DW.db2 = 0U;
  DevkitBench_DW.step = 0U;

  /* End of SystemInitialize for SubSystem: '<Root>/Control10ms' */

  /* SystemInitialize for Atomic SubSystem: '<Root>/Diag1000ms' */
  /* SystemInitialize for MATLAB Function: '<S4>/Timing' */
  DevkitBench_DW.last_l = 0U;
  DevkitBench_DW.slowMax = 0U;
  DevkitBench_DW.slowN = 0U;
  DevkitBench_DW.missN = 0U;

  /* End of SystemInitialize for SubSystem: '<Root>/Diag1000ms' */

  /* SystemInitialize for Atomic SubSystem: '<Root>/Fast5ms' */
  /* InitializeConditions for RateTransition generated from: '<S5>/IirPid' */
  DevkitBench_DW.TmpRTBAtIirPidInport2_Buffer0 =
    DevkitBench_P.TmpRTBAtIirPidInport2_InitialCo;

  /* SystemInitialize for MATLAB Function: '<S5>/IirPid' */
  DevkitBench_DW.z1 = 0.0F;
  DevkitBench_DW.z2 = 0.0F;
  DevkitBench_DW.integ = 0.0F;
  DevkitBench_DW.prev = 0.0F;

  /* End of SystemInitialize for SubSystem: '<Root>/Fast5ms' */

  /* SystemInitialize for Atomic SubSystem: '<Root>/Slow100ms' */
  /* SystemInitialize for MATLAB Function: '<S7>/SlowAlg' */
  memset(&DevkitBench_DW.buf[0], 0, sizeof(real32_T) << 7U);
  DevkitBench_DW.idx = 1U;

  /* SystemInitialize for MATLAB Function: '<S7>/SlowMiss' */
  DevkitBench_DW.last_not_empty = false;
  DevkitBench_DW.nMiss = 0U;

  /* SystemInitialize for MATLAB Function: '<S7>/Heartbeat' */
  DevkitBench_DW.c_p = 0U;

  /* End of SystemInitialize for SubSystem: '<Root>/Slow100ms' */

  /* SystemInitialize for MATLAB Function: '<S6>/Can1Count' */
  DevkitBench_DW.c_o = 0U;

  /* SystemInitialize for MATLAB Function: '<S6>/UartCount' */
  DevkitBench_DW.c = 0U;
}

/* Model terminate function */
void DevkitBench_terminate(void)
{
  /* (no terminate code required) */
}

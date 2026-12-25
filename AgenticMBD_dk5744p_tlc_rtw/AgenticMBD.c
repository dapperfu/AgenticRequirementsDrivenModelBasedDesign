/*
 * AgenticMBD.c
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "AgenticMBD".
 *
 * Model version              : 1.1
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Fri Dec 25 17:41:38 2026
 *
 * Target selection: devkit_MPC5744P_tlc.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "AgenticMBD.h"
#include "xcp.h"
#include "dk_hal.h"
#include "rtwtypes.h"
#include "AgenticMBD_private.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Exported block signals */
uint32_T XCP_MEAS(uart_rx_count, "rate_20ms");                /* '<S7>/UartLogic' */
extern __typeof__(capture_hz) XCP_MEAS(capture_hz, "rate_20ms");
uint32_T capture_hz[2];                /* '<S7>/CaptureCalc' */
extern __typeof__(capture_permille) XCP_MEAS(capture_permille, "rate_20ms");
uint32_T capture_permille[2];          /* '<S7>/CaptureCalc' */
uint32_T XCP_MEAS(can1_rx_overflow, "rate_20ms");             /* '<S7>/Can1Overflow' */
uint32_T XCP_MEAS(can1_tx_oneshot_count, "rate_20ms");        /* '<S7>/Can1OneShot' */
uint32_T XCP_MEAS(can1_rx_count, "rate_20ms");                /* '<S7>/Can1Logic' */
uint32_T XCP_MEAS(can1_tx_count, "rate_20ms");                /* '<S7>/Can1Logic' */
uint32_T XCP_MEAS(stm_now, "rate_100ms");                      /* '<S2>/StmEnd' */
uint32_T XCP_MEAS(slow_ticks, "rate_100ms");                   /* '<S2>/SlowTiming' */
uint32_T XCP_MEAS(slow_max_ticks, "rate_100ms");               /* '<S2>/SlowTiming' */
uint32_T XCP_MEAS(fft_peak_bin, "rate_100ms");                 /* '<S2>/SlowModel' */
uint32_T XCP_MEAS(reset_cause, "rate_1000ms");                  /* '<S1>/ResetCause' */
uint32_T XCP_MEAS(wdg_service_count, "rate_1000ms");            /* '<S1>/WdgCount' */
extern __typeof__(task_response_us) XCP_MEAS(task_response_us, "rate_1000ms");
uint32_T task_response_us[7];          /* '<S1>/ProfileSplit' */
extern __typeof__(task_max_us) XCP_MEAS(task_max_us, "rate_1000ms");
uint32_T task_max_us[7];               /* '<S1>/ProfileSplit' */
extern __typeof__(task_deadline_miss) XCP_MEAS(task_deadline_miss, "rate_1000ms");
uint32_T task_deadline_miss[7];        /* '<S1>/ProfileSplit' */
extern __typeof__(task_jitter_us) XCP_MEAS(task_jitter_us, "rate_1000ms");
uint32_T task_jitter_us[7];            /* '<S1>/ProfileSplit' */
extern __typeof__(task_cpu_utilization) XCP_MEAS(task_cpu_utilization, "rate_1000ms");
uint32_T task_cpu_utilization[7];      /* '<S1>/ProfileSplit' */
extern __typeof__(task_stack_high_water) XCP_MEAS(task_stack_high_water, "rate_1000ms");
uint32_T task_stack_high_water[7];     /* '<S1>/ProfileSplit' */
uint32_T XCP_MEAS(slow_overruns, "rate_1000ms");                /* '<S1>/ProfileSplit' */
real32_T XCP_MEAS(algorithm_out, "rate_5ms");                /* '<S8>/FastModel' */
real32_T XCP_MEAS(alg_iir_out, "rate_5ms");                  /* '<S8>/FastModel' */
real32_T XCP_MEAS(pot_norm, "rate_10ms");                     /* '<S3>/RgbControl' */
real32_T XCP_MEAS(kalman_est, "rate_10ms");                   /* '<S3>/Kalman' */
real32_T XCP_MEAS(alg_solver_out, "rate_100ms");               /* '<S2>/SlowModel' */
uint16_T XCP_MEAS(pot_raw, "rate_1ms");                      /* '<S4>/Pot' */
extern __typeof__(adc_ext) XCP_MEAS(adc_ext, "rate_1ms");
uint16_T adc_ext[2];                   /* '<S4>/AdcCopy' */
extern __typeof__(capture_valid) XCP_MEAS(capture_valid, "rate_20ms");
uint8_T capture_valid[2];              /* '<S7>/CaptureCalc' */
uint8_T XCP_MEAS(rgb_active, "rate_10ms");                    /* '<S3>/RgbControl' */
extern __typeof__(rgb_out) XCP_MEAS(rgb_out, "rate_10ms");
uint8_T rgb_out[3];                    /* '<S3>/RgbControl' */
uint8_T XCP_MEAS(gpio_in, "rate_10ms");                       /* '<S3>/GpioPack' */
uint8_T XCP_MEAS(heartbeat, "rate_100ms");                     /* '<S2>/HeartbeatCounter' */
uint8_T XCP_MEAS(init_done, "rate_1000ms");                     /* '<S1>/WdgCount' */

/* Exported block parameters */
extern __typeof__(cal_pot_override) XCP_CAL(cal_pot_override);
real32_T cal_pot_override = 0.0F;      /* Variable: cal_pot_override
                                        * Referenced by:
                                        *   '<S2>/SlowModel'
                                        *   '<S3>/Kalman'
                                        *   '<S3>/RgbControl'
                                        *   '<S8>/FastModel'
                                        */
extern __typeof__(gain) XCP_CAL(gain);
real32_T gain = 1.0F;                  /* Variable: gain
                                        * Referenced by: '<S8>/FastModel'
                                        */
extern __typeof__(compare_hz) XCP_CAL(compare_hz);
uint32_T compare_hz[2] = { 100U, 200U } ;/* Variable: compare_hz
                                          * Referenced by: '<S7>/CompareCal'
                                          */

extern __typeof__(pwm_hz) XCP_CAL(pwm_hz);
uint32_T pwm_hz[4] = { 1000U, 2000U, 3000U, 4000U } ;/* Variable: pwm_hz
                                                      * Referenced by: '<S3>/PwmCal'
                                                      */

extern __typeof__(workload) XCP_CAL(workload);
uint32_T workload = 64U;               /* Variable: workload
                                        * Referenced by: '<S2>/SlowModel'
                                        */
extern __typeof__(pwm) XCP_CAL(pwm);
uint16_T pwm[4] = { 100U, 250U, 500U, 750U } ;/* Variable: pwm
                                               * Referenced by: '<S3>/PwmCal'
                                               */

extern __typeof__(cal_can1_tx_request) XCP_CAL(cal_can1_tx_request);
uint8_T cal_can1_tx_request = 0U;      /* Variable: cal_can1_tx_request
                                        * Referenced by: '<S7>/Can1OneShot'
                                        */
extern __typeof__(cal_pot_override_en) XCP_CAL(cal_pot_override_en);
uint8_T cal_pot_override_en = 0U;      /* Variable: cal_pot_override_en
                                        * Referenced by:
                                        *   '<S2>/SlowModel'
                                        *   '<S3>/Kalman'
                                        *   '<S3>/RgbControl'
                                        *   '<S8>/FastModel'
                                        */
extern __typeof__(cal_stall_task) XCP_CAL(cal_stall_task);
uint8_T cal_stall_task = 0U;           /* Variable: cal_stall_task
                                        * Referenced by: '<S1>/StallInject'
                                        */
extern __typeof__(gpio_out) XCP_CAL(gpio_out);
uint8_T gpio_out = 0U;                 /* Variable: gpio_out
                                        * Referenced by: '<S3>/GpioUnpack'
                                        */
extern __typeof__(rgb_b) XCP_CAL(rgb_b);
uint8_T rgb_b = 0U;                    /* Variable: rgb_b
                                        * Referenced by: '<S3>/RgbControl'
                                        */
extern __typeof__(rgb_g) XCP_CAL(rgb_g);
uint8_T rgb_g = 0U;                    /* Variable: rgb_g
                                        * Referenced by: '<S3>/RgbControl'
                                        */
extern __typeof__(rgb_mode) XCP_CAL(rgb_mode);
uint8_T rgb_mode = 0U;                 /* Variable: rgb_mode
                                        * Referenced by: '<S3>/RgbControl'
                                        */
extern __typeof__(rgb_r) XCP_CAL(rgb_r);
uint8_T rgb_r = 32U;                   /* Variable: rgb_r
                                        * Referenced by: '<S3>/RgbControl'
                                        */

/* Block signals (default storage) */
B_AgenticMBD_T AgenticMBD_B;

/* Block states (default storage) */
DW_AgenticMBD_T AgenticMBD_DW;

/* Real-time model */
static RT_MODEL_AgenticMBD_T AgenticMBD_M_;
RT_MODEL_AgenticMBD_T *const AgenticMBD_M = &AgenticMBD_M_;

/* Forward declaration for local functions */
static void FFTImplementationCallback_doHal(const real32_T x[128], int32_T
  xoffInit, creal32_T y[128]);

/*
 * System initialize for atomic system:
 *    '<S5>/SoftPwmBlue'
 *    '<S5>/SoftPwmGreen'
 *    '<S5>/SoftPwmRed'
 */
void AgenticMBD_SoftPwmBlue_Init(DW_SoftPwmBlue_AgenticMBD_T *localDW)
{
  localDW->acc = 0.0F;
}

/*
 * Output and update for atomic system:
 *    '<S5>/SoftPwmBlue'
 *    '<S5>/SoftPwmGreen'
 *    '<S5>/SoftPwmRed'
 */
void AgenticMBD_SoftPwmBlue(real32_T rtu_duty, boolean_T *rty_on,
  DW_SoftPwmBlue_AgenticMBD_T *localDW)
{
  real32_T x;
  x = rtu_duty;
  if (rtIsInfF(rtu_duty) || rtIsNaNF(rtu_duty)) {
    x = 0.0F;
  }

  localDW->acc += fminf(fmaxf(x, 0.0F), 1.0F);
  *rty_on = (localDW->acc >= 1.0F);
  if (*rty_on) {
    localDW->acc--;
  }
}

real_T rt_roundd_snf(real_T u)
{
  real_T y;
  if (fabs(u) < 4.503599627370496E+15) {
    if (u >= 0.5) {
      y = floor(u + 0.5);
    } else if (u > -0.5) {
      y = u * 0.0;
    } else {
      y = ceil(u - 0.5);
    }
  } else {
    y = u;
  }

  return y;
}

/* Function for MATLAB Function: '<S2>/SlowModel' */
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
void AgenticMBD_step0(void)            /* Sample time: [0.001s, 0.0s] */
{
  int32_T i;
  uint32_T qY;
  uint32_T rtb_Output_p;
  uint16_T rtb_buf[128];

  /* Update the flag to indicate when data transfers from
   *  Sample time: [0.001s, 0.0s] to Sample time: [0.005s, 0.0s]  */
  (AgenticMBD_M->Timing.RateInteraction.TID0_1)++;
  if ((AgenticMBD_M->Timing.RateInteraction.TID0_1) > 4) {
    AgenticMBD_M->Timing.RateInteraction.TID0_1 = 0;
  }

  /* Update the flag to indicate when data transfers from
   *  Sample time: [0.001s, 0.0s] to Sample time: [0.01s, 0.0s]  */
  (AgenticMBD_M->Timing.RateInteraction.TID0_2)++;
  if ((AgenticMBD_M->Timing.RateInteraction.TID0_2) > 9) {
    AgenticMBD_M->Timing.RateInteraction.TID0_2 = 0;
  }

  /* Update the flag to indicate when data transfers from
   *  Sample time: [0.001s, 0.0s] to Sample time: [0.1s, 0.0s]  */
  (AgenticMBD_M->Timing.RateInteraction.TID0_4)++;
  if ((AgenticMBD_M->Timing.RateInteraction.TID0_4) > 99) {
    AgenticMBD_M->Timing.RateInteraction.TID0_4 = 0;
  }

  /* Update the flag to indicate when data transfers from
   *  Sample time: [0.001s, 0.0s] to Sample time: [1.0s, 0.0s]  */
  (AgenticMBD_M->Timing.RateInteraction.TID0_5)++;
  if ((AgenticMBD_M->Timing.RateInteraction.TID0_5) > 999) {
    AgenticMBD_M->Timing.RateInteraction.TID0_5 = 0;
  }

  /* RateTransition: '<Root>/RtDuty1' */
  if (AgenticMBD_M->Timing.RateInteraction.TID0_2 == 1) {
    /* RateTransition: '<Root>/RtDuty1' */
    AgenticMBD_B.RtDuty1 = AgenticMBD_DW.RtDuty1_Buffer0;

    /* RateTransition: '<Root>/RtDuty2' */
    AgenticMBD_B.RtDuty2 = AgenticMBD_DW.RtDuty2_Buffer0;

    /* RateTransition: '<Root>/RtDuty3' */
    AgenticMBD_B.RtDuty3 = AgenticMBD_DW.RtDuty3_Buffer0;
  }

  /* End of RateTransition: '<Root>/RtDuty1' */

  /* Outputs for Atomic SubSystem: '<Root>/Rate1ms_RgbPwm' */
  /* MATLAB Function: '<S5>/SoftPwmRed' */
  AgenticMBD_SoftPwmBlue(AgenticMBD_B.RtDuty1, &AgenticMBD_B.on,
    &AgenticMBD_DW.sf_SoftPwmRed);

  /* S-Function (sfun_dk5744p_rgb_led): '<S5>/LedRed' */
  /* DK-0003 Board RGB LED Channel */
  dk_blk_rgb_led_step((uint8_t)0U, (uint8_t)AgenticMBD_B.on, (uint8_t *)
                      &AgenticMBD_B.LedRed);

  /* MATLAB Function: '<S5>/SoftPwmGreen' */
  AgenticMBD_SoftPwmBlue(AgenticMBD_B.RtDuty2, &AgenticMBD_B.on_m,
    &AgenticMBD_DW.sf_SoftPwmGreen);

  /* S-Function (sfun_dk5744p_rgb_led): '<S5>/LedGreen' */
  /* DK-0003 Board RGB LED Channel */
  dk_blk_rgb_led_step((uint8_t)1U, (uint8_t)AgenticMBD_B.on_m, (uint8_t *)
                      &AgenticMBD_B.LedGreen);

  /* MATLAB Function: '<S5>/SoftPwmBlue' */
  AgenticMBD_SoftPwmBlue(AgenticMBD_B.RtDuty3, &AgenticMBD_B.on_h,
    &AgenticMBD_DW.sf_SoftPwmBlue);

  /* S-Function (sfun_dk5744p_rgb_led): '<S5>/LedBlue' */
  /* DK-0003 Board RGB LED Channel */
  dk_blk_rgb_led_step((uint8_t)2U, (uint8_t)AgenticMBD_B.on_h, (uint8_t *)
                      &AgenticMBD_B.LedBlue);

  /* End of Outputs for SubSystem: '<Root>/Rate1ms_RgbPwm' */

  /* Outputs for Atomic SubSystem: '<Root>/Rate1ms_Adc' */
  /* MATLAB Function: '<S4>/TraceEnter' */
  if (!AgenticMBD_DW.done_not_empty) {
    AgenticMBD_DW.done_not_empty = true;
    dk_gpio_init(84, 1, 0, 0);
    dk_gpio_init(85, 1, 0, 0);
    dk_gpio_init(86, 1, 0, 0);
    dk_gpio_init(87, 1, 0, 0);
  }

  dk_gpio_write(84, 1);

  /* End of MATLAB Function: '<S4>/TraceEnter' */

  /* S-Function (sfun_dk5744p_potentiometer): '<S4>/Pot' */
  /* DK-0005 Board Potentiometer */
  dk_blk_potentiometer_step((uint16_t *)&pot_raw, (uint8_t *)
    &AgenticMBD_B.Pot_o2);

  /* MATLAB Function: '<S4>/PotBuffer' */
  rtb_Output_p = AgenticMBD_DW.head - ((AgenticMBD_DW.head >> 7) << 7);
  AgenticMBD_DW.head = rtb_Output_p + 1U;
  if (rtb_Output_p + 1U < rtb_Output_p) {
    AgenticMBD_DW.head = MAX_uint32_T;
  }

  AgenticMBD_DW.ring[(int32_T)AgenticMBD_DW.head - 1] = pot_raw;
  for (i = 0; i < 128; i++) {
    qY = (AgenticMBD_DW.head + (uint32_T)i) + 1U;
    if (qY < AgenticMBD_DW.head) {
      qY = MAX_uint32_T;
    }

    rtb_Output_p = (qY - (((qY - 1U) >> 7) << 7)) - 1U;
    qY = rtb_Output_p + 1U;
    if (rtb_Output_p + 1U < rtb_Output_p) {
      qY = MAX_uint32_T;
    }

    rtb_buf[i] = AgenticMBD_DW.ring[(int32_T)qY - 1];
  }

  /* End of MATLAB Function: '<S4>/PotBuffer' */

  /* UnitDelay: '<S34>/Output' */
  rtb_Output_p = AgenticMBD_DW.Output_DSTATE_i;

  /* S-Function (sfun_dk5744p_adc_read): '<S4>/AdcExt0' */
  /* DK-0006 ADC Single Conversion */
  dk_blk_adc_read_step((uint8_t)0U, (uint8_t)1U, (uint16_t *)
                       &AgenticMBD_B.AdcExt0_o1, (uint8_t *)
                       &AgenticMBD_B.AdcExt0_o2);

  /* S-Function (sfun_dk5744p_adc_read): '<S4>/AdcExt1' */
  /* DK-0006 ADC Single Conversion */
  dk_blk_adc_read_step((uint8_t)0U, (uint8_t)14U, (uint16_t *)
                       &AgenticMBD_B.AdcExt1_o1, (uint8_t *)
                       &AgenticMBD_B.AdcExt1_o2);

  /* SignalConversion: '<S4>/AdcCopy' */
  adc_ext[0] = AgenticMBD_B.AdcExt0_o1;
  adc_ext[1] = AgenticMBD_B.AdcExt1_o1;

  /* MATLAB Function: '<S4>/TraceExit' */
  dk_gpio_write(84, 0);

  /* Update for UnitDelay: '<S34>/Output' incorporates:
   *  Constant: '<S38>/FixPt Constant'
   *  Sum: '<S38>/FixPt Sum1'
   */
  AgenticMBD_DW.Output_DSTATE_i++;

  /* End of Outputs for SubSystem: '<Root>/Rate1ms_Adc' */

  /* RateTransition: '<Root>/RtAlive0' */
  if (AgenticMBD_M->Timing.RateInteraction.TID0_5 == 1) {
    AgenticMBD_DW.RtAlive0_Buffer = rtb_Output_p;
  }

  /* End of RateTransition: '<Root>/RtAlive0' */

  /* RateTransition: '<Root>/RtPotBuf' */
  if (AgenticMBD_M->Timing.RateInteraction.TID0_4 == 1) {
    memcpy(&AgenticMBD_DW.RtPotBuf_Buffer[0], &rtb_buf[0], sizeof(uint16_T) <<
           7U);
  }

  /* End of RateTransition: '<Root>/RtPotBuf' */

  /* RateTransition: '<Root>/RtPotControl' */
  if (AgenticMBD_M->Timing.RateInteraction.TID0_2 == 1) {
    AgenticMBD_DW.RtPotControl_Buffer = pot_raw;
  }

  /* End of RateTransition: '<Root>/RtPotControl' */

  /* RateTransition: '<Root>/RtPotFast' */
  if (AgenticMBD_M->Timing.RateInteraction.TID0_1 == 1) {
    AgenticMBD_DW.RtPotFast_Buffer = pot_raw;
  }

  /* End of RateTransition: '<Root>/RtPotFast' */

  /* RateTransition: '<Root>/RtPotSlow' */
  if (AgenticMBD_M->Timing.RateInteraction.TID0_4 == 1) {
    AgenticMBD_DW.RtPotSlow_Buffer = pot_raw;
  }

  /* End of RateTransition: '<Root>/RtPotSlow' */

  /* Outputs for Atomic SubSystem: '<Root>/Rate1ms_Xcp' */
  /* MATLAB Function: '<S6>/TraceEnter' */
  dk_gpio_write(87, 1);

  /* S-Function (sfun_dk5744p_xcp_can): '<S6>/XcpCan' */
  /* DK-0027 XCP Server on CAN */
  dk_blk_xcp_can_step((uint8_t)0U, (uint32_t)1365U, (uint32_t)1366U, (uint8_t)0U,
                      (uint16_t)8U, (uint16_t)256U, "AgenticMBD");

  /* MATLAB Function: '<S6>/TraceExit' */
  dk_gpio_write(87, 0);

  /* End of Outputs for SubSystem: '<Root>/Rate1ms_Xcp' */
}

/* Model step function for TID1 */
void AgenticMBD_step1(void)            /* Sample time: [0.005s, 0.0s] */
{
  real32_T deriv;
  real32_T err;
  real32_T f;
  real32_T f_tmp;
  uint32_T rtb_Output;

  /* Update the flag to indicate when data transfers from
   *  Sample time: [0.005s, 0.0s] to Sample time: [1.0s, 0.0s]  */
  (AgenticMBD_M->Timing.RateInteraction.TID1_5)++;
  if ((AgenticMBD_M->Timing.RateInteraction.TID1_5) > 199) {
    AgenticMBD_M->Timing.RateInteraction.TID1_5 = 0;
  }

  /* Outputs for Atomic SubSystem: '<Root>/Rate5ms_Fast' */
  /* UnitDelay: '<S55>/Output' */
  rtb_Output = AgenticMBD_DW.Output_DSTATE;

  /* MATLAB Function: '<S8>/FastModel' incorporates:
   *  RateTransition: '<Root>/RtPotFast'
   */
  err = gain;
  if (rtIsInfF(gain) || rtIsNaNF(gain)) {
    err = 1.0F;
  }

  if (cal_pot_override_en != 0) {
    f = cal_pot_override;
    if (rtIsInfF(cal_pot_override) || rtIsNaNF(cal_pot_override)) {
      f = 0.0F;
    }
  } else {
    f = (real32_T)AgenticMBD_DW.RtPotFast_Buffer / 4095.0F;
  }

  deriv = fminf(fmaxf(f, 0.0F), 1.0F);
  f_tmp = 0.0055427174F * deriv;
  f = f_tmp + AgenticMBD_DW.x1;
  AgenticMBD_DW.x1 = (0.011085435F * deriv - -1.7786318F * f) + AgenticMBD_DW.x2;
  AgenticMBD_DW.x2 = f_tmp - 0.80080265F * f;
  err = fminf(fmaxf(err, 0.0F), 10.0F) * f - AgenticMBD_DW.plant;
  AgenticMBD_DW.integ = fminf(fmaxf(err * 0.005F + AgenticMBD_DW.integ, -10.0F),
    10.0F);
  deriv = (err - AgenticMBD_DW.prevErr) / 0.005F;
  AgenticMBD_DW.prevErr = err;
  AgenticMBD_DW.plant += (((2.0F * err + 5.0F * AgenticMBD_DW.integ) + 0.01F *
    deriv) - AgenticMBD_DW.plant) * 0.099999994F;
  if (!rtIsInfF(AgenticMBD_DW.x1) && !rtIsNaNF(AgenticMBD_DW.x1) && (!rtIsInfF
       (AgenticMBD_DW.x2) && !rtIsNaNF(AgenticMBD_DW.x2)) && (!rtIsInfF
       (AgenticMBD_DW.plant) && !rtIsNaNF(AgenticMBD_DW.plant))) {
  } else {
    AgenticMBD_DW.x1 = 0.0F;
    AgenticMBD_DW.x2 = 0.0F;
    AgenticMBD_DW.integ = 0.0F;
    AgenticMBD_DW.prevErr = 0.0F;
    AgenticMBD_DW.plant = 0.0F;
  }

  algorithm_out = AgenticMBD_DW.plant;
  alg_iir_out = f;

  /* End of MATLAB Function: '<S8>/FastModel' */

  /* Update for UnitDelay: '<S55>/Output' incorporates:
   *  Constant: '<S57>/FixPt Constant'
   *  Sum: '<S57>/FixPt Sum1'
   */
  AgenticMBD_DW.Output_DSTATE++;

  /* End of Outputs for SubSystem: '<Root>/Rate5ms_Fast' */

  /* RateTransition: '<Root>/RtAlive1' */
  if (AgenticMBD_M->Timing.RateInteraction.TID1_5 == 1) {
    AgenticMBD_DW.RtAlive1_Buffer = rtb_Output;
  }

  /* End of RateTransition: '<Root>/RtAlive1' */
}

/* Model step function for TID2 */
void AgenticMBD_step2(void)            /* Sample time: [0.01s, 0.0s] */
{
  real32_T k;
  real32_T rtb_db;
  real32_T rtb_dg;
  real32_T x;
  uint32_T rtb_Output;
  uint32_T varargin_1;
  uint16_T tmp;
  uint8_T calMode;
  boolean_T b;
  boolean_T press2;
  boolean_T st1;

  /* Update the flag to indicate when data transfers from
   *  Sample time: [0.01s, 0.0s] to Sample time: [0.1s, 0.0s]  */
  (AgenticMBD_M->Timing.RateInteraction.TID2_4)++;
  if ((AgenticMBD_M->Timing.RateInteraction.TID2_4) > 9) {
    AgenticMBD_M->Timing.RateInteraction.TID2_4 = 0;
  }

  /* Update the flag to indicate when data transfers from
   *  Sample time: [0.01s, 0.0s] to Sample time: [1.0s, 0.0s]  */
  (AgenticMBD_M->Timing.RateInteraction.TID2_5)++;
  if ((AgenticMBD_M->Timing.RateInteraction.TID2_5) > 99) {
    AgenticMBD_M->Timing.RateInteraction.TID2_5 = 0;
  }

  /* RateTransition: '<Root>/RtHeartbeat' */
  if (AgenticMBD_M->Timing.RateInteraction.TID2_4 == 1) {
    /* RateTransition: '<Root>/RtHeartbeat' */
    AgenticMBD_B.RtHeartbeat = AgenticMBD_DW.RtHeartbeat_Buffer0;
  }

  /* End of RateTransition: '<Root>/RtHeartbeat' */

  /* Outputs for Atomic SubSystem: '<Root>/Rate10ms_Control' */
  /* MATLAB Function: '<S3>/TraceEnter' */
  dk_gpio_write(85, 1);

  /* MATLAB Function: '<S3>/Kalman' incorporates:
   *  RateTransition: '<Root>/RtPotControl'
   */
  if (cal_pot_override_en != 0) {
    x = cal_pot_override;
    if (rtIsInfF(cal_pot_override) || rtIsNaNF(cal_pot_override)) {
      x = 0.0F;
    }
  } else {
    x = (real32_T)AgenticMBD_DW.RtPotControl_Buffer / 4095.0F;
  }

  AgenticMBD_DW.p += 0.0001F;
  k = AgenticMBD_DW.p / (AgenticMBD_DW.p + 0.01F);
  AgenticMBD_DW.x += (fminf(fmaxf(x, 0.0F), 1.0F) - AgenticMBD_DW.x) * k;
  AgenticMBD_DW.p *= 1.0F - k;
  if (!rtIsInfF(AgenticMBD_DW.x) && !rtIsNaNF(AgenticMBD_DW.x) && (!rtIsInfF
       (AgenticMBD_DW.p) && !rtIsNaNF(AgenticMBD_DW.p))) {
  } else {
    AgenticMBD_DW.x = 0.0F;
    AgenticMBD_DW.p = 1.0F;
  }

  kalman_est = AgenticMBD_DW.x;

  /* End of MATLAB Function: '<S3>/Kalman' */

  /* S-Function (sfun_dk5744p_user_switch): '<S3>/Sw1' */
  /* DK-0004 Board User Switch */
  dk_blk_user_switch_step((uint8_t)0U, (uint8_t *)&AgenticMBD_B.Sw1_o1, (uint8_t
    *)&AgenticMBD_B.Sw1_o2);

  /* S-Function (sfun_dk5744p_user_switch): '<S3>/Sw2' */
  /* DK-0004 Board User Switch */
  dk_blk_user_switch_step((uint8_t)1U, (uint8_t *)&AgenticMBD_B.Sw2_o1, (uint8_t
    *)&AgenticMBD_B.Sw2_o2);

  /* MATLAB Function: '<S3>/RgbControl' incorporates:
   *  RateTransition: '<Root>/RtPotControl'
   */
  if (cal_pot_override_en != 0) {
    x = cal_pot_override;
    if (rtIsInfF(cal_pot_override) || rtIsNaNF(cal_pot_override)) {
      x = 0.0F;
    }
  } else {
    x = (real32_T)AgenticMBD_DW.RtPotControl_Buffer / 4095.0F;
  }

  x = fminf(fmaxf(x, 0.0F), 1.0F);
  if (rgb_mode <= 2) {
    calMode = rgb_mode;
  } else {
    calMode = 2U;
  }

  if (calMode != AgenticMBD_DW.lastCal) {
    AgenticMBD_DW.mode = calMode;
    AgenticMBD_DW.lastCal = calMode;
  }

  st1 = AgenticMBD_DW.st1;
  b = false;
  if (AgenticMBD_B.Sw1_o1 != AgenticMBD_DW.st1) {
    rtb_Output = AgenticMBD_DW.cnt1 + 1U;
    if (AgenticMBD_DW.cnt1 + 1U > 255U) {
      rtb_Output = 255U;
    }

    calMode = (uint8_T)rtb_Output;
    if ((uint8_T)rtb_Output >= 3) {
      st1 = AgenticMBD_B.Sw1_o1;
      calMode = 0U;
      b = AgenticMBD_B.Sw1_o1;
    }
  } else {
    calMode = 0U;
  }

  AgenticMBD_DW.st1 = st1;
  AgenticMBD_DW.cnt1 = calMode;
  st1 = AgenticMBD_DW.st2;
  press2 = false;
  if (AgenticMBD_B.Sw2_o1 != AgenticMBD_DW.st2) {
    rtb_Output = AgenticMBD_DW.cnt2 + 1U;
    if (AgenticMBD_DW.cnt2 + 1U > 255U) {
      rtb_Output = 255U;
    }

    calMode = (uint8_T)rtb_Output;
    if ((uint8_T)rtb_Output >= 3) {
      st1 = AgenticMBD_B.Sw2_o1;
      calMode = 0U;
      press2 = AgenticMBD_B.Sw2_o1;
    }
  } else {
    calMode = 0U;
  }

  AgenticMBD_DW.st2 = st1;
  AgenticMBD_DW.cnt2 = calMode;
  if (b) {
    rtb_Output = AgenticMBD_DW.mode + 1U;
    if (AgenticMBD_DW.mode + 1U > 255U) {
      rtb_Output = 255U;
    }

    AgenticMBD_DW.mode = (uint8_T)((uint8_T)rtb_Output - (uint32_T)((int32_T)
      ((uint8_T)rtb_Output / 3U) * 3));
  }

  if (press2) {
    AgenticMBD_DW.mode = 0U;
  }

  switch (AgenticMBD_DW.mode) {
   case 1U:
    k = x;
    rtb_dg = 0.0F;
    rtb_db = 1.0F - x;
    break;

   case 2U:
    k = 0.0F;
    rtb_dg = (real32_T)AgenticMBD_B.RtHeartbeat / 255.0F;
    rtb_db = 0.0F;
    break;

   default:
    k = (real32_T)rgb_r / 255.0F;
    rtb_dg = (real32_T)rgb_g / 255.0F;
    rtb_db = (real32_T)rgb_b / 255.0F;
    break;
  }

  rgb_active = AgenticMBD_DW.mode;
  rgb_out[0] = (uint8_T)roundf(k * 255.0F);
  rgb_out[1] = (uint8_T)roundf(rtb_dg * 255.0F);
  rgb_out[2] = (uint8_T)roundf(rtb_db * 255.0F);
  pot_norm = x;

  /* End of MATLAB Function: '<S3>/RgbControl' */

  /* UnitDelay: '<S24>/Output' */
  rtb_Output = AgenticMBD_DW.Output_DSTATE_f;

  /* MATLAB Function: '<S3>/PwmCal' */
  if (pwm[0] <= 1000) {
    tmp = pwm[0];
  } else {
    tmp = 1000U;
  }

  AgenticMBD_B.duty_n[0] = (real32_T)tmp / 1000.0F;
  if (pwm_hz[0] >= 20U) {
    varargin_1 = pwm_hz[0];
  } else {
    varargin_1 = 20U;
  }

  if (varargin_1 <= 20000U) {
    AgenticMBD_B.hz[0] = varargin_1;
  } else {
    AgenticMBD_B.hz[0] = 20000U;
  }

  if (pwm[1] <= 1000) {
    tmp = pwm[1];
  } else {
    tmp = 1000U;
  }

  AgenticMBD_B.duty_n[1] = (real32_T)tmp / 1000.0F;
  if (pwm_hz[1] >= 20U) {
    varargin_1 = pwm_hz[1];
  } else {
    varargin_1 = 20U;
  }

  if (varargin_1 <= 20000U) {
    AgenticMBD_B.hz[1] = varargin_1;
  } else {
    AgenticMBD_B.hz[1] = 20000U;
  }

  if (pwm[2] <= 1000) {
    tmp = pwm[2];
  } else {
    tmp = 1000U;
  }

  AgenticMBD_B.duty_n[2] = (real32_T)tmp / 1000.0F;
  if (pwm_hz[2] >= 20U) {
    varargin_1 = pwm_hz[2];
  } else {
    varargin_1 = 20U;
  }

  if (varargin_1 <= 20000U) {
    AgenticMBD_B.hz[2] = varargin_1;
  } else {
    AgenticMBD_B.hz[2] = 20000U;
  }

  if (pwm[3] <= 1000) {
    tmp = pwm[3];
  } else {
    tmp = 1000U;
  }

  AgenticMBD_B.duty_n[3] = (real32_T)tmp / 1000.0F;
  if (pwm_hz[3] >= 20U) {
    varargin_1 = pwm_hz[3];
  } else {
    varargin_1 = 20U;
  }

  if (varargin_1 <= 20000U) {
    AgenticMBD_B.hz[3] = varargin_1;
  } else {
    AgenticMBD_B.hz[3] = 20000U;
  }

  /* End of MATLAB Function: '<S3>/PwmCal' */

  /* S-Function (sfun_dk5744p_flexpwm_output): '<S3>/Pwm0' */
  /* DK-0015 FlexPWM Output */
  dk_blk_flexpwm_output_step((uint8_t)0U, (uint8_t)0U, (uint8_t)0U, (uint16_t)
    58U, (uint32_t)1000U, (float)AgenticMBD_B.duty_n[0], (uint32_t)
    AgenticMBD_B.hz[0], (uint8_t *)&AgenticMBD_B.Pwm0);

  /* S-Function (sfun_dk5744p_flexpwm_output): '<S3>/Pwm1' */
  /* DK-0015 FlexPWM Output */
  dk_blk_flexpwm_output_step((uint8_t)0U, (uint8_t)1U, (uint8_t)0U, (uint16_t)
    39U, (uint32_t)2000U, (float)AgenticMBD_B.duty_n[1], (uint32_t)
    AgenticMBD_B.hz[1], (uint8_t *)&AgenticMBD_B.Pwm1);

  /* S-Function (sfun_dk5744p_flexpwm_output): '<S3>/Pwm2' */
  /* DK-0015 FlexPWM Output */
  dk_blk_flexpwm_output_step((uint8_t)0U, (uint8_t)2U, (uint8_t)0U, (uint16_t)
    99U, (uint32_t)3000U, (float)AgenticMBD_B.duty_n[2], (uint32_t)
    AgenticMBD_B.hz[2], (uint8_t *)&AgenticMBD_B.Pwm2);

  /* S-Function (sfun_dk5744p_flexpwm_output): '<S3>/Pwm3' */
  /* DK-0015 FlexPWM Output */
  dk_blk_flexpwm_output_step((uint8_t)0U, (uint8_t)3U, (uint8_t)0U, (uint16_t)
    102U, (uint32_t)4000U, (float)AgenticMBD_B.duty_n[3], (uint32_t)
    AgenticMBD_B.hz[3], (uint8_t *)&AgenticMBD_B.Pwm3);

  /* S-Function (sfun_dk5744p_digital_input): '<S3>/GpioIn0' */
  /* DK-0002 SIUL2 Digital Input */
  dk_blk_digital_input_step((uint16_t)71U, (uint8_t)2U, (uint8_t *)
    &AgenticMBD_B.GpioIn0_o1, (uint8_t *)&AgenticMBD_B.GpioIn0_o2);

  /* S-Function (sfun_dk5744p_digital_input): '<S3>/GpioIn1' */
  /* DK-0002 SIUL2 Digital Input */
  dk_blk_digital_input_step((uint16_t)64U, (uint8_t)2U, (uint8_t *)
    &AgenticMBD_B.GpioIn1_o1, (uint8_t *)&AgenticMBD_B.GpioIn1_o2);

  /* S-Function (sfun_dk5744p_digital_input): '<S3>/GpioIn2' */
  /* DK-0002 SIUL2 Digital Input */
  dk_blk_digital_input_step((uint16_t)70U, (uint8_t)2U, (uint8_t *)
    &AgenticMBD_B.GpioIn2_o1, (uint8_t *)&AgenticMBD_B.GpioIn2_o2);

  /* S-Function (sfun_dk5744p_digital_input): '<S3>/GpioIn3' */
  /* DK-0002 SIUL2 Digital Input */
  dk_blk_digital_input_step((uint16_t)66U, (uint8_t)2U, (uint8_t *)
    &AgenticMBD_B.GpioIn3_o1, (uint8_t *)&AgenticMBD_B.GpioIn3_o2);

  /* MATLAB Function: '<S3>/GpioPack' */
  gpio_in = (uint8_T)((((AgenticMBD_B.GpioIn1_o1 << 1) + AgenticMBD_B.GpioIn0_o1)
                       + (AgenticMBD_B.GpioIn2_o1 << 2)) +
                      (AgenticMBD_B.GpioIn3_o1 << 3));

  /* MATLAB Function: '<S3>/GpioUnpack' */
  if (gpio_out <= 15) {
    calMode = gpio_out;
  } else {
    calMode = 15U;
  }

  AgenticMBD_B.o0 = ((calMode & 1U) != 0U);
  AgenticMBD_B.o1 = ((calMode & 2U) != 0U);
  AgenticMBD_B.o2 = ((calMode & 4U) != 0U);
  AgenticMBD_B.o3 = ((calMode & 8U) != 0U);

  /* End of MATLAB Function: '<S3>/GpioUnpack' */

  /* S-Function (sfun_dk5744p_digital_output): '<S3>/GpioOut0' */
  /* DK-0001 SIUL2 Digital Output */
  dk_blk_digital_output_step((uint16_t)53U, (uint8_t)0U, (uint8_t)
    AgenticMBD_B.o0, (uint8_t *)&AgenticMBD_B.GpioOut0);

  /* S-Function (sfun_dk5744p_digital_output): '<S3>/GpioOut1' */
  /* DK-0001 SIUL2 Digital Output */
  dk_blk_digital_output_step((uint16_t)54U, (uint8_t)0U, (uint8_t)
    AgenticMBD_B.o1, (uint8_t *)&AgenticMBD_B.GpioOut1);

  /* S-Function (sfun_dk5744p_digital_output): '<S3>/GpioOut2' */
  /* DK-0001 SIUL2 Digital Output */
  dk_blk_digital_output_step((uint16_t)55U, (uint8_t)0U, (uint8_t)
    AgenticMBD_B.o2, (uint8_t *)&AgenticMBD_B.GpioOut2);

  /* S-Function (sfun_dk5744p_digital_output): '<S3>/GpioOut3' */
  /* DK-0001 SIUL2 Digital Output */
  dk_blk_digital_output_step((uint16_t)56U, (uint8_t)0U, (uint8_t)
    AgenticMBD_B.o3, (uint8_t *)&AgenticMBD_B.GpioOut3);

  /* MATLAB Function: '<S3>/TraceExit' */
  dk_gpio_write(85, 0);

  /* Update for UnitDelay: '<S24>/Output' incorporates:
   *  Constant: '<S32>/FixPt Constant'
   *  Sum: '<S32>/FixPt Sum1'
   */
  AgenticMBD_DW.Output_DSTATE_f++;

  /* End of Outputs for SubSystem: '<Root>/Rate10ms_Control' */

  /* RateTransition: '<Root>/RtAlive2' */
  if (AgenticMBD_M->Timing.RateInteraction.TID2_5 == 1) {
    AgenticMBD_DW.RtAlive2_Buffer = rtb_Output;
  }

  /* End of RateTransition: '<Root>/RtAlive2' */

  /* RateTransition: '<Root>/RtDuty1' */
  AgenticMBD_DW.RtDuty1_Buffer0 = k;

  /* RateTransition: '<Root>/RtDuty2' */
  AgenticMBD_DW.RtDuty2_Buffer0 = rtb_dg;

  /* RateTransition: '<Root>/RtDuty3' */
  AgenticMBD_DW.RtDuty3_Buffer0 = rtb_db;
}

/* Model step function for TID3 */
void AgenticMBD_step3(void)            /* Sample time: [0.02s, 0.0s] */
{
  int32_T i;
  uint32_T qY;
  uint32_T rtb_Output;
  int16_T hz_idx_0;
  uint8_T age;
  boolean_T send;

  /* Update the flag to indicate when data transfers from
   *  Sample time: [0.02s, 0.0s] to Sample time: [1.0s, 0.0s]  */
  (AgenticMBD_M->Timing.RateInteraction.TID3_5)++;
  if ((AgenticMBD_M->Timing.RateInteraction.TID3_5) > 49) {
    AgenticMBD_M->Timing.RateInteraction.TID3_5 = 0;
  }

  /* Outputs for Atomic SubSystem: '<Root>/Rate20ms_Periph' */
  /* UnitDelay: '<S45>/Output' */
  rtb_Output = AgenticMBD_DW.Output_DSTATE_c;

  /* S-Function (sfun_dk5744p_can_receive): '<S7>/Can1Rx' */
  /* DK-0010 FlexCAN Receive */
  dk_blk_can_receive_step((uint8_t)1U, (uint32_t)769U, (uint8_t)0U, (uint32_t)
    2047U, (uint8_t *)&AgenticMBD_B.Can1RxApp[0], (uint8_t *)
    &AgenticMBD_B.Can1Rx_o2, (uint8_t *)&AgenticMBD_B.Can1Rx_o3, (uint8_t *)
    &AgenticMBD_B.Can1Rx_o4);

  /* MATLAB Function: '<S7>/Can1Logic' */
  qY = AgenticMBD_DW.seq_h + 1U;
  if (AgenticMBD_DW.seq_h + 1U > 255U) {
    qY = 255U;
  }

  AgenticMBD_DW.seq_h = (uint8_T)qY;
  if (AgenticMBD_B.Can1Rx_o3) {
    qY = AgenticMBD_DW.n_e + 1U;
    if (AgenticMBD_DW.n_e + 1U < AgenticMBD_DW.n_e) {
      qY = MAX_uint32_T;
    }

    AgenticMBD_DW.n_e = qY;
  }

  for (i = 0; i < 8; i++) {
    AgenticMBD_B.tx_m[i] = 0U;
  }

  AgenticMBD_B.tx_m[0] = AgenticMBD_DW.seq_h;
  AgenticMBD_B.tx_m[4] = (uint8_T)(AgenticMBD_DW.n_e >> 24);
  AgenticMBD_B.tx_m[5] = (uint8_T)(AgenticMBD_DW.n_e >> 16 & 255U);
  AgenticMBD_B.tx_m[6] = (uint8_T)(AgenticMBD_DW.n_e >> 8 & 255U);
  AgenticMBD_B.tx_m[7] = (uint8_T)(AgenticMBD_DW.n_e & 255U);
  can1_rx_count = AgenticMBD_DW.n_e;
  qY = AgenticMBD_DW.txCount + 1U;
  if (AgenticMBD_DW.txCount + 1U < AgenticMBD_DW.txCount) {
    qY = MAX_uint32_T;
  }

  AgenticMBD_DW.txCount = qY;
  can1_tx_count = AgenticMBD_DW.txCount;

  /* End of MATLAB Function: '<S7>/Can1Logic' */

  /* MATLAB Function: '<S7>/Can1Overflow' */
  if (AgenticMBD_B.Can1Rx_o4 == 5) {
    qY = AgenticMBD_DW.c + 1U;
    if (AgenticMBD_DW.c + 1U < AgenticMBD_DW.c) {
      qY = MAX_uint32_T;
    }

    AgenticMBD_DW.c = qY;
  }

  can1_rx_overflow = AgenticMBD_DW.c;

  /* End of MATLAB Function: '<S7>/Can1Overflow' */

  /* S-Function (sfun_dk5744p_can_transmit): '<S7>/Can1Tx' */
  /* DK-0009 FlexCAN Transmit */
  dk_blk_can_transmit_step((uint8_t)1U, (uint32_t)768U, (uint8_t)0U, (uint8_t)8U,
    (const uint8_t *)&AgenticMBD_B.tx_m[0], (uint8_t *)&AgenticMBD_B.Can1Tx);

  /* MATLAB Function: '<S7>/Can1OneShot' */
  send = ((cal_can1_tx_request != AgenticMBD_DW.last) && (cal_can1_tx_request !=
           0));
  AgenticMBD_DW.last = cal_can1_tx_request;
  if (send) {
    qY = AgenticMBD_DW.c_g + 1U;
    if (AgenticMBD_DW.c_g + 1U < AgenticMBD_DW.c_g) {
      qY = MAX_uint32_T;
    }

    AgenticMBD_DW.c_g = qY;
  }

  for (i = 0; i < 8; i++) {
    AgenticMBD_B.tx_a[i] = 0U;
  }

  AgenticMBD_B.tx_a[0] = cal_can1_tx_request;
  AgenticMBD_B.tx_a[4] = (uint8_T)(AgenticMBD_DW.c_g >> 24);
  AgenticMBD_B.tx_a[5] = (uint8_T)(AgenticMBD_DW.c_g >> 16 & 255U);
  AgenticMBD_B.tx_a[6] = (uint8_T)(AgenticMBD_DW.c_g >> 8 & 255U);
  AgenticMBD_B.tx_a[7] = (uint8_T)(AgenticMBD_DW.c_g & 255U);
  can1_tx_oneshot_count = AgenticMBD_DW.c_g;

  /* Outputs for Enabled SubSystem: '<S7>/Can1OneShotTx' incorporates:
   *  EnablePort: '<S48>/Enable'
   */
  if (send) {
    /* S-Function (sfun_dk5744p_can_transmit): '<S48>/Tx' */
    /* DK-0009 FlexCAN Transmit */
    dk_blk_can_transmit_step((uint8_t)1U, (uint32_t)770U, (uint8_t)0U, (uint8_t)
      8U, (const uint8_t *)&AgenticMBD_B.tx_a[0], (uint8_t *)&AgenticMBD_B.Tx);
  }

  /* End of MATLAB Function: '<S7>/Can1OneShot' */
  /* End of Outputs for SubSystem: '<S7>/Can1OneShotTx' */

  /* S-Function (sfun_dk5744p_etimer_capture): '<S7>/Cap0' */
  /* DK-0016 eTimer Capture */
  dk_blk_etimer_capture_step((uint8_t)0U, (uint8_t)0U, (uint32_t *)
    &AgenticMBD_B.Cap0_o1, (uint32_t *)&AgenticMBD_B.Cap0_o2, (uint8_t *)
    &AgenticMBD_B.Cap0_o3, (uint8_t *)&AgenticMBD_B.Cap0_o4);

  /* S-Function (sfun_dk5744p_etimer_capture): '<S7>/Cap1' */
  /* DK-0016 eTimer Capture */
  dk_blk_etimer_capture_step((uint8_t)0U, (uint8_t)1U, (uint32_t *)
    &AgenticMBD_B.Cap1_o1, (uint32_t *)&AgenticMBD_B.Cap1_o2, (uint8_t *)
    &AgenticMBD_B.Cap1_o3, (uint8_t *)&AgenticMBD_B.Cap1_o4);

  /* MATLAB Function: '<S7>/CompareCal' */
  AgenticMBD_B.duty = 0.5F;

  /* MATLAB Function: '<S7>/CaptureCalc' */
  if (AgenticMBD_B.Cap0_o3) {
    age = 0U;
    AgenticMBD_DW.age[0] = 0U;
  } else {
    age = AgenticMBD_DW.age[0];
    if (AgenticMBD_DW.age[0] < 255) {
      age = (uint8_T)(AgenticMBD_DW.age[0] + 1);
      AgenticMBD_DW.age[0]++;
    }
  }

  capture_valid[0] = (uint8_T)(age <= 5);
  capture_hz[0] = 0U;
  capture_permille[0] = 0U;
  if (AgenticMBD_B.Cap0_o1 != 0U) {
    capture_hz[0] = (uint32_T)(int32_T)rt_roundd_snf(1.25E+6 / (real_T)
      AgenticMBD_B.Cap0_o1);
    capture_permille[0] = (uint32_T)rt_roundd_snf(fmin(1000.0, (real_T)
      AgenticMBD_B.Cap0_o2 * 1000.0 / (real_T)AgenticMBD_B.Cap0_o1));
  }

  /* MATLAB Function: '<S7>/CompareCal' */
  if (compare_hz[0] >= 1U) {
    qY = compare_hz[0];
  } else {
    qY = 1U;
  }

  if (qY <= 20000U) {
    hz_idx_0 = (int16_T)qY;
  } else {
    hz_idx_0 = 20000;
  }

  /* MATLAB Function: '<S7>/CaptureCalc' */
  if (AgenticMBD_B.Cap1_o3) {
    age = 0U;
    AgenticMBD_DW.age[1] = 0U;
  } else {
    age = AgenticMBD_DW.age[1];
    if (AgenticMBD_DW.age[1] < 255) {
      age = (uint8_T)(AgenticMBD_DW.age[1] + 1);
      AgenticMBD_DW.age[1]++;
    }
  }

  capture_valid[1] = (uint8_T)(age <= 5);
  capture_hz[1] = 0U;
  capture_permille[1] = 0U;
  if (AgenticMBD_B.Cap1_o1 != 0U) {
    capture_hz[1] = (uint32_T)(int32_T)rt_roundd_snf(1.25E+6 / (real_T)
      AgenticMBD_B.Cap1_o1);
    capture_permille[1] = (uint32_T)rt_roundd_snf(fmin(1000.0, (real_T)
      AgenticMBD_B.Cap1_o2 * 1000.0 / (real_T)AgenticMBD_B.Cap1_o1));
  }

  /* MATLAB Function: '<S7>/CompareCal' */
  if (compare_hz[1] >= 1U) {
    qY = compare_hz[1];
  } else {
    qY = 1U;
  }

  AgenticMBD_B.hz0 = (uint32_T)hz_idx_0;
  if (qY <= 20000U) {
    AgenticMBD_B.hz1 = qY;
  } else {
    AgenticMBD_B.hz1 = 20000U;
  }

  /* S-Function (sfun_dk5744p_etimer_pwm): '<S7>/Compare0' */
  /* DK-0031 eTimer PWM Output */
  dk_blk_etimer_pwm_step((uint8_t)28U, (uint32_t)100U, (uint8_t)0U, (float)
    AgenticMBD_B.duty, (uint32_t)AgenticMBD_B.hz0, (uint8_t *)
    &AgenticMBD_B.Compare0);

  /* S-Function (sfun_dk5744p_etimer_pwm): '<S7>/Compare1' */
  /* DK-0031 eTimer PWM Output */
  dk_blk_etimer_pwm_step((uint8_t)29U, (uint32_t)200U, (uint8_t)0U, (float)
    AgenticMBD_B.duty, (uint32_t)AgenticMBD_B.hz1, (uint8_t *)
    &AgenticMBD_B.Compare1);

  /* S-Function (sfun_dk5744p_uart_receive): '<S7>/UartRx' */
  /* DK-0012 LINFlexD UART Receive */
  dk_blk_uart_receive_step((uint8_t)1U, (uint8_t *)&AgenticMBD_B.UartRx_o1[0],
    (uint8_t *)&AgenticMBD_B.UartRx_o2, (uint8_t *)&AgenticMBD_B.UartRx_o3);

  /* MATLAB Function: '<S7>/UartLogic' */
  for (i = 0; i < 8; i++) {
    qY = AgenticMBD_DW.seq + (uint32_T)i;
    if (qY > 255U) {
      qY = 255U;
    }

    AgenticMBD_B.tx[i] = (uint8_T)qY;
  }

  qY = AgenticMBD_DW.seq + 8U;
  if (AgenticMBD_DW.seq + 8U > 255U) {
    qY = 255U;
  }

  AgenticMBD_DW.seq = (uint8_T)qY;
  AgenticMBD_B.len = 8U;
  qY = AgenticMBD_DW.n + AgenticMBD_B.UartRx_o2;
  if (qY < AgenticMBD_DW.n) {
    qY = MAX_uint32_T;
  }

  AgenticMBD_DW.n = qY;
  uart_rx_count = AgenticMBD_DW.n;

  /* End of MATLAB Function: '<S7>/UartLogic' */

  /* S-Function (sfun_dk5744p_uart_transmit): '<S7>/UartTx' */
  /* DK-0011 LINFlexD UART Transmit */
  dk_blk_uart_transmit_step((uint8_t)1U, (const uint8_t *)&AgenticMBD_B.tx[0],
    (uint8_t)AgenticMBD_B.len, (uint8_t *)&AgenticMBD_B.UartTx_o1, (uint8_t *)
    &AgenticMBD_B.UartTx_o2);

  /* Update for UnitDelay: '<S45>/Output' incorporates:
   *  Constant: '<S53>/FixPt Constant'
   *  Sum: '<S53>/FixPt Sum1'
   */
  AgenticMBD_DW.Output_DSTATE_c++;

  /* End of Outputs for SubSystem: '<Root>/Rate20ms_Periph' */

  /* RateTransition: '<Root>/RtAlive3' */
  if (AgenticMBD_M->Timing.RateInteraction.TID3_5 == 1) {
    AgenticMBD_DW.RtAlive3_Buffer = rtb_Output;
  }

  /* End of RateTransition: '<Root>/RtAlive3' */
}

/* Model step function for TID4 */
void AgenticMBD_step4(void)            /* Sample time: [0.1s, 0.0s] */
{
  int32_T d_k;
  int32_T e_k;
  int32_T i;
  real32_T x[128];
  real32_T c_x;
  real32_T r;
  real32_T x_0;
  uint32_T iters;
  uint32_T rtb_Output;
  uint16_T tmp;

  /* Update the flag to indicate when data transfers from
   *  Sample time: [0.1s, 0.0s] to Sample time: [1.0s, 0.0s]  */
  (AgenticMBD_M->Timing.RateInteraction.TID4_5)++;
  if ((AgenticMBD_M->Timing.RateInteraction.TID4_5) > 9) {
    AgenticMBD_M->Timing.RateInteraction.TID4_5 = 0;
  }

  /* Outputs for Atomic SubSystem: '<Root>/Rate100ms_Slow' */
  /* MATLAB Function: '<S2>/TraceEnter' */
  dk_gpio_write(86, 1);

  /* MATLAB Function: '<S2>/HeartbeatCounter' */
  tmp = (uint16_T)((AgenticMBD_DW.c_j - (uint32_T)(((AgenticMBD_DW.c_j + 1) >> 8)
    << 8)) + 1U);
  if (tmp > 255) {
    tmp = 255U;
  }

  AgenticMBD_DW.c_j = (uint8_T)tmp;
  heartbeat = AgenticMBD_DW.c_j;

  /* End of MATLAB Function: '<S2>/HeartbeatCounter' */

  /* SignalConversion generated from: '<S2>/HeartbeatTx' */
  AgenticMBD_B.Heartbeat[0] = heartbeat;
  for (i = 0; i < 7; i++) {
    AgenticMBD_B.Heartbeat[i + 1] = 0U;
  }

  /* End of SignalConversion generated from: '<S2>/HeartbeatTx' */

  /* S-Function (sfun_dk5744p_can_transmit): '<S2>/HeartbeatTx' */
  /* DK-0009 FlexCAN Transmit */
  dk_blk_can_transmit_step((uint8_t)0U, (uint32_t)256U, (uint8_t)0U, (uint8_t)1U,
    (const uint8_t *)&AgenticMBD_B.Heartbeat[0], (uint8_t *)
    &AgenticMBD_B.HeartbeatTx);

  /* UnitDelay: '<S16>/Output' */
  rtb_Output = AgenticMBD_DW.Output_DSTATE_e;

  /* S-Function (sfun_dk5744p_stm_counter): '<S2>/StmStart' */
  /* DK-0008 STM Free-running Counter */
  dk_blk_stm_counter_step((uint32_t *)&AgenticMBD_B.StmStart_o1, (uint8_t *)
    &AgenticMBD_B.StmStart_o2);

  /* MATLAB Function: '<S2>/SlowModel' incorporates:
   *  RateTransition: '<Root>/RtPotBuf'
   *  RateTransition: '<Root>/RtPotSlow'
   */
  if (cal_pot_override_en != 0) {
    c_x = cal_pot_override;
    if (rtIsInfF(cal_pot_override) || rtIsNaNF(cal_pot_override)) {
      c_x = 0.0F;
    }
  } else {
    c_x = (real32_T)AgenticMBD_DW.RtPotSlow_Buffer / 4095.0F;
  }

  c_x = fminf(fmaxf(c_x, 0.0F), 1.0F);
  for (i = 0; i < 128; i++) {
    AgenticMBD_B.x[i] = (real32_T)AgenticMBD_DW.RtPotBuf_Buffer[i] / 4095.0F;
  }

  r = AgenticMBD_B.x[0];
  for (i = 0; i < 127; i++) {
    r += AgenticMBD_B.x[i + 1];
  }

  r /= 128.0F;
  for (i = 0; i < 128; i++) {
    x[i] = AgenticMBD_B.x[i] - r;
  }

  FFTImplementationCallback_doHal(x, 0, AgenticMBD_B.y);
  for (i = 0; i < 128; i++) {
    AgenticMBD_B.x[i] = rt_hypotf_snf(AgenticMBD_B.y[i].re, AgenticMBD_B.y[i].im);
  }

  if (!rtIsNaNF(AgenticMBD_B.x[1])) {
    i = 1;
  } else {
    i = 0;
    d_k = 2;
    while (d_k < 64) {
      if (!rtIsNaNF(AgenticMBD_B.x[d_k])) {
        i = d_k;
        break;
      } else {
        d_k++;
      }
    }
  }

  if (i == 0) {
    d_k = 1;
  } else {
    r = AgenticMBD_B.x[i];
    d_k = i;
    for (e_k = i + 1; e_k < 64; e_k++) {
      x_0 = AgenticMBD_B.x[e_k];
      if (r < x_0) {
        r = x_0;
        d_k = e_k;
      }
    }
  }

  fft_peak_bin = (uint32_T)d_k;
  r = 1.0F;
  if (workload <= 256U) {
    iters = workload;
  } else {
    iters = 256U;
  }

  if (iters > 20U) {
    iters = 20U;
  }

  i = 0;
  while ((i < 20) && ((uint32_T)i + 1U <= iters)) {
    if (rtIsNaNF(r)) {
      x_0 = (rtNaNF);
    } else {
      x_0 = powf(r, 3.0F);
    }

    r -= ((x_0 + r) - (c_x + 1.0F)) / (r * r * 3.0F + 1.0F);
    i++;
  }

  if (rtIsInfF(r) || rtIsNaNF(r)) {
    r = 0.0F;
  }

  alg_solver_out = r;

  /* S-Function (sfun_dk5744p_stm_counter): '<S2>/StmEnd' */
  /* DK-0008 STM Free-running Counter */
  dk_blk_stm_counter_step((uint32_t *)&stm_now, (uint8_t *)
    &AgenticMBD_B.StmEnd_o2);

  /* MATLAB Function: '<S2>/SlowTiming' incorporates:
   *  MATLAB Function: '<S2>/SlowModel'
   */
  iters = stm_now - AgenticMBD_B.StmStart_o1;
  if (iters > stm_now) {
    iters = 0U;
  }

  if (iters > AgenticMBD_DW.mx) {
    AgenticMBD_DW.mx = iters;
  }

  slow_max_ticks = AgenticMBD_DW.mx;
  slow_ticks = iters;

  /* End of MATLAB Function: '<S2>/SlowTiming' */

  /* MATLAB Function: '<S2>/TraceExit' */
  dk_gpio_write(86, 0);

  /* Update for UnitDelay: '<S16>/Output' incorporates:
   *  Constant: '<S22>/FixPt Constant'
   *  Sum: '<S22>/FixPt Sum1'
   */
  AgenticMBD_DW.Output_DSTATE_e++;

  /* End of Outputs for SubSystem: '<Root>/Rate100ms_Slow' */

  /* RateTransition: '<Root>/RtAlive4' */
  if (AgenticMBD_M->Timing.RateInteraction.TID4_5 == 1) {
    AgenticMBD_DW.RtAlive4_Buffer = rtb_Output;
  }

  /* End of RateTransition: '<Root>/RtAlive4' */

  /* RateTransition: '<Root>/RtHeartbeat' */
  AgenticMBD_DW.RtHeartbeat_Buffer0 = heartbeat;
}

/* Model step function for TID5 */
void AgenticMBD_step5(void)            /* Sample time: [1.0s, 0.0s] */
{
  int32_T i;
  uint32_T rtb_TmpSignalConversionAtSFunct[6];
  uint32_T rtb_TmpSignalConversionAtSFun_0;
  boolean_T x_data[6];
  boolean_T y;

  /* Outputs for Atomic SubSystem: '<Root>/Rate1000ms_Diag' */
  /* S-Function (sfun_dk5744p_rt_profile): '<S1>/Prof0' */
  /* DK-0032 Runtime Task Profile */
  dk_blk_rt_profile_step((uint8_t)0U, (uint32_t *)&AgenticMBD_B.ProfCat[0],
    (uint8_t *)&AgenticMBD_B.Prof0_o2);

  /* S-Function (sfun_dk5744p_rt_profile): '<S1>/Prof1' */
  /* DK-0032 Runtime Task Profile */
  dk_blk_rt_profile_step((uint8_t)1U, (uint32_t *)&AgenticMBD_B.ProfCat[6],
    (uint8_t *)&AgenticMBD_B.Prof1_o2);

  /* S-Function (sfun_dk5744p_rt_profile): '<S1>/Prof2' */
  /* DK-0032 Runtime Task Profile */
  dk_blk_rt_profile_step((uint8_t)2U, (uint32_t *)&AgenticMBD_B.ProfCat[12],
    (uint8_t *)&AgenticMBD_B.Prof2_o2);

  /* S-Function (sfun_dk5744p_rt_profile): '<S1>/Prof3' */
  /* DK-0032 Runtime Task Profile */
  dk_blk_rt_profile_step((uint8_t)3U, (uint32_t *)&AgenticMBD_B.ProfCat[18],
    (uint8_t *)&AgenticMBD_B.Prof3_o2);

  /* S-Function (sfun_dk5744p_rt_profile): '<S1>/Prof4' */
  /* DK-0032 Runtime Task Profile */
  dk_blk_rt_profile_step((uint8_t)4U, (uint32_t *)&AgenticMBD_B.ProfCat[24],
    (uint8_t *)&AgenticMBD_B.Prof4_o2);

  /* S-Function (sfun_dk5744p_rt_profile): '<S1>/Prof5' */
  /* DK-0032 Runtime Task Profile */
  dk_blk_rt_profile_step((uint8_t)5U, (uint32_t *)&AgenticMBD_B.ProfCat[30],
    (uint8_t *)&AgenticMBD_B.Prof5_o2);

  /* S-Function (sfun_dk5744p_rt_profile): '<S1>/Prof6' */
  /* DK-0032 Runtime Task Profile */
  dk_blk_rt_profile_step((uint8_t)6U, (uint32_t *)&AgenticMBD_B.ProfCat[36],
    (uint8_t *)&AgenticMBD_B.Prof6_o2);

  /* MATLAB Function: '<S1>/ProfileSplit' incorporates:
   *  Concatenate: '<S1>/ProfCat'
   */
  for (i = 0; i < 7; i++) {
    task_response_us[i] = AgenticMBD_B.ProfCat[6 * i];
    task_max_us[i] = AgenticMBD_B.ProfCat[6 * i + 1];
    task_deadline_miss[i] = AgenticMBD_B.ProfCat[6 * i + 2];
    task_jitter_us[i] = AgenticMBD_B.ProfCat[6 * i + 3];
    task_cpu_utilization[i] = AgenticMBD_B.ProfCat[6 * i + 4];
    task_stack_high_water[i] = AgenticMBD_B.ProfCat[6 * i + 5];
  }

  slow_overruns = AgenticMBD_B.ProfCat[26];

  /* End of MATLAB Function: '<S1>/ProfileSplit' */

  /* SignalConversion generated from: '<S11>/ SFunction ' incorporates:
   *  MATLAB Function: '<S1>/StallInject'
   *  RateTransition: '<Root>/RtAlive0'
   *  RateTransition: '<Root>/RtAlive1'
   *  RateTransition: '<Root>/RtAlive2'
   *  RateTransition: '<Root>/RtAlive3'
   *  RateTransition: '<Root>/RtAlive4'
   *  UnitDelay: '<S9>/Output'
   */
  rtb_TmpSignalConversionAtSFunct[0] = AgenticMBD_DW.RtAlive0_Buffer;
  rtb_TmpSignalConversionAtSFunct[1] = AgenticMBD_DW.RtAlive1_Buffer;
  rtb_TmpSignalConversionAtSFunct[2] = AgenticMBD_DW.RtAlive2_Buffer;
  rtb_TmpSignalConversionAtSFunct[3] = AgenticMBD_DW.RtAlive3_Buffer;
  rtb_TmpSignalConversionAtSFunct[4] = AgenticMBD_DW.RtAlive4_Buffer;
  rtb_TmpSignalConversionAtSFunct[5] = AgenticMBD_DW.Output_DSTATE_k;

  /* MATLAB Function: '<S1>/StallInject' */
  if (!AgenticMBD_DW.held_not_empty) {
    for (i = 0; i < 6; i++) {
      AgenticMBD_DW.held[i] = rtb_TmpSignalConversionAtSFunct[i];
    }

    AgenticMBD_DW.held_not_empty = true;
  }

  if ((cal_stall_task >= 1) && (cal_stall_task <= 5)) {
    rtb_TmpSignalConversionAtSFunct[cal_stall_task - 1] =
      AgenticMBD_DW.held[cal_stall_task - 1];
  }

  for (i = 0; i < 6; i++) {
    rtb_TmpSignalConversionAtSFun_0 = rtb_TmpSignalConversionAtSFunct[i];
    AgenticMBD_DW.held[i] = rtb_TmpSignalConversionAtSFun_0;

    /* MATLAB Function: '<S1>/WatchdogHealth' */
    x_data[i] = (rtb_TmpSignalConversionAtSFun_0 != AgenticMBD_DW.lastAlive[i]);
  }

  /* MATLAB Function: '<S1>/WatchdogHealth' */
  y = true;
  i = 0;
  while (i < 6) {
    if (!x_data[i]) {
      y = false;
      break;
    } else {
      i++;
    }
  }

  if (y) {
    for (i = 0; i < 6; i++) {
      x_data[i] = (task_deadline_miss[i] == AgenticMBD_DW.lastMiss[i]);
    }

    i = 0;
    while (i < 6) {
      if (!x_data[i]) {
        y = false;
        break;
      } else {
        i++;
      }
    }
  }

  AgenticMBD_B.kick = (AgenticMBD_DW.started && y);
  for (i = 0; i < 6; i++) {
    AgenticMBD_DW.lastAlive[i] = rtb_TmpSignalConversionAtSFunct[i];
    AgenticMBD_DW.lastMiss[i] = task_deadline_miss[i];
  }

  AgenticMBD_DW.started = true;

  /* S-Function (sfun_dk5744p_watchdog): '<S1>/Watchdog' */
  /* DK-0024 SWT Watchdog */
  dk_blk_watchdog_step((uint32_t)2000U, (uint8_t)AgenticMBD_B.kick, (uint8_t *)
                       &AgenticMBD_B.Watchdog);

  /* MATLAB Function: '<S1>/WdgCount' */
  if (AgenticMBD_B.kick) {
    rtb_TmpSignalConversionAtSFun_0 = AgenticMBD_DW.c_e + 1U;
    if (AgenticMBD_DW.c_e + 1U < AgenticMBD_DW.c_e) {
      rtb_TmpSignalConversionAtSFun_0 = MAX_uint32_T;
    }

    AgenticMBD_DW.c_e = rtb_TmpSignalConversionAtSFun_0;
  }

  wdg_service_count = AgenticMBD_DW.c_e;
  init_done = 1U;

  /* End of MATLAB Function: '<S1>/WdgCount' */

  /* S-Function (sfun_dk5744p_pit_counter): '<S1>/PitExperiment' */
  /* DK-0007 PIT Channel Counter */
  dk_blk_pit_counter_step((uint8_t)1U, (uint32_t)40000000U, (uint32_t *)
    &AgenticMBD_B.PitExperiment_o1, (uint8_t *)&AgenticMBD_B.PitExperiment_o2);

  /* S-Function (sfun_dk5744p_reset_cause): '<S1>/ResetCause' */
  /* DK-0023 Reset Cause */
  dk_blk_reset_cause_step((uint32_t *)&reset_cause, (uint8_t *)
    &AgenticMBD_B.ResetCause_o2);

  /* Update for UnitDelay: '<S9>/Output' incorporates:
   *  Constant: '<S14>/FixPt Constant'
   *  Sum: '<S14>/FixPt Sum1'
   */
  AgenticMBD_DW.Output_DSTATE_k++;

  /* End of Outputs for SubSystem: '<Root>/Rate1000ms_Diag' */
}

/* Model initialize function */
void AgenticMBD_initialize(void)
{
  /* Registration code */

  /* initialize real-time model */
  (void) memset((void *)AgenticMBD_M, 0,
                sizeof(RT_MODEL_AgenticMBD_T));

  /* Set task counter limit used by the static main program */
  (AgenticMBD_M)->Timing.TaskCounters.cLimit[0] = 1;
  (AgenticMBD_M)->Timing.TaskCounters.cLimit[1] = 5;
  (AgenticMBD_M)->Timing.TaskCounters.cLimit[2] = 10;
  (AgenticMBD_M)->Timing.TaskCounters.cLimit[3] = 20;
  (AgenticMBD_M)->Timing.TaskCounters.cLimit[4] = 100;
  (AgenticMBD_M)->Timing.TaskCounters.cLimit[5] = 1000;

  /* block I/O */
  (void) memset(((void *) &AgenticMBD_B), 0,
                sizeof(B_AgenticMBD_T));

  /* exported global signals */
  uart_rx_count = 0U;
  capture_hz[0] = 0U;
  capture_hz[1] = 0U;
  capture_permille[0] = 0U;
  capture_permille[1] = 0U;
  can1_rx_overflow = 0U;
  can1_tx_oneshot_count = 0U;
  can1_rx_count = 0U;
  can1_tx_count = 0U;
  stm_now = 0U;
  slow_ticks = 0U;
  slow_max_ticks = 0U;
  fft_peak_bin = 0U;
  reset_cause = 0U;
  wdg_service_count = 0U;

  {
    int32_T i;
    for (i = 0; i < 7; i++) {
      task_response_us[i] = 0U;
    }
  }

  {
    int32_T i;
    for (i = 0; i < 7; i++) {
      task_max_us[i] = 0U;
    }
  }

  {
    int32_T i;
    for (i = 0; i < 7; i++) {
      task_deadline_miss[i] = 0U;
    }
  }

  {
    int32_T i;
    for (i = 0; i < 7; i++) {
      task_jitter_us[i] = 0U;
    }
  }

  {
    int32_T i;
    for (i = 0; i < 7; i++) {
      task_cpu_utilization[i] = 0U;
    }
  }

  {
    int32_T i;
    for (i = 0; i < 7; i++) {
      task_stack_high_water[i] = 0U;
    }
  }

  slow_overruns = 0U;
  algorithm_out = 0.0F;
  alg_iir_out = 0.0F;
  pot_norm = 0.0F;
  kalman_est = 0.0F;
  alg_solver_out = 0.0F;
  pot_raw = 0U;
  adc_ext[0] = 0U;
  adc_ext[1] = 0U;
  capture_valid[0] = 0U;
  capture_valid[1] = 0U;
  rgb_active = 0U;
  rgb_out[0] = 0U;
  rgb_out[1] = 0U;
  rgb_out[2] = 0U;
  gpio_in = 0U;
  heartbeat = 0U;
  init_done = 0U;

  /* states (dwork) */
  (void) memset((void *)&AgenticMBD_DW, 0,
                sizeof(DW_AgenticMBD_T));

  /* Start for RateTransition: '<Root>/RtDuty1' */
  AgenticMBD_B.RtDuty1 = 0.0F;

  /* Start for RateTransition: '<Root>/RtDuty2' */
  AgenticMBD_B.RtDuty2 = 0.0F;

  /* Start for RateTransition: '<Root>/RtDuty3' */
  AgenticMBD_B.RtDuty3 = 0.0F;

  /* Start for Atomic SubSystem: '<Root>/Rate1ms_RgbPwm' */
  /* Start for S-Function (sfun_dk5744p_rgb_led): '<S5>/LedRed' */

  /* DK-0003 Board RGB LED Channel: initialize before the first output (DP-010) */
  (void)dk_blk_rgb_led_init((uint8_t)0U);

  /* Start for S-Function (sfun_dk5744p_rgb_led): '<S5>/LedGreen' */

  /* DK-0003 Board RGB LED Channel: initialize before the first output (DP-010) */
  (void)dk_blk_rgb_led_init((uint8_t)1U);

  /* Start for S-Function (sfun_dk5744p_rgb_led): '<S5>/LedBlue' */

  /* DK-0003 Board RGB LED Channel: initialize before the first output (DP-010) */
  (void)dk_blk_rgb_led_init((uint8_t)2U);

  /* End of Start for SubSystem: '<Root>/Rate1ms_RgbPwm' */

  /* Start for Atomic SubSystem: '<Root>/Rate1ms_Adc' */
  /* Start for S-Function (sfun_dk5744p_potentiometer): '<S4>/Pot' */

  /* DK-0005 Board Potentiometer: initialize before the first output (DP-010) */
  (void)dk_blk_potentiometer_init();

  /* Start for S-Function (sfun_dk5744p_adc_read): '<S4>/AdcExt0' */

  /* DK-0006 ADC Single Conversion: initialize before the first output (DP-010) */
  (void)dk_blk_adc_read_init((uint8_t)0U, (uint8_t)1U);

  /* Start for S-Function (sfun_dk5744p_adc_read): '<S4>/AdcExt1' */

  /* DK-0006 ADC Single Conversion: initialize before the first output (DP-010) */
  (void)dk_blk_adc_read_init((uint8_t)0U, (uint8_t)14U);

  /* End of Start for SubSystem: '<Root>/Rate1ms_Adc' */

  /* Start for Atomic SubSystem: '<Root>/Rate1ms_Xcp' */
  /* Start for S-Function (sfun_dk5744p_xcp_can): '<S6>/XcpCan' */

  /* DK-0027 XCP Server on CAN: initialize before the first output (DP-010) */
  (void)dk_blk_xcp_can_init((uint8_t)0U, (uint32_t)1365U, (uint32_t)1366U,
    (uint8_t)0U, (uint16_t)8U, (uint16_t)256U, "AgenticMBD");

  /* End of Start for SubSystem: '<Root>/Rate1ms_Xcp' */

  /* Start for RateTransition: '<Root>/RtHeartbeat' */
  AgenticMBD_B.RtHeartbeat = 0U;

  /* Start for Atomic SubSystem: '<Root>/Rate10ms_Control' */
  /* Start for S-Function (sfun_dk5744p_user_switch): '<S3>/Sw1' */

  /* DK-0004 Board User Switch: initialize before the first output (DP-010) */
  (void)dk_blk_user_switch_init((uint8_t)0U);

  /* Start for S-Function (sfun_dk5744p_user_switch): '<S3>/Sw2' */

  /* DK-0004 Board User Switch: initialize before the first output (DP-010) */
  (void)dk_blk_user_switch_init((uint8_t)1U);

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

  /* Start for S-Function (sfun_dk5744p_digital_input): '<S3>/GpioIn0' */

  /* DK-0002 SIUL2 Digital Input: initialize before the first output (DP-010) */
  (void)dk_blk_digital_input_init((uint16_t)71U, (uint8_t)2U);

  /* Start for S-Function (sfun_dk5744p_digital_input): '<S3>/GpioIn1' */

  /* DK-0002 SIUL2 Digital Input: initialize before the first output (DP-010) */
  (void)dk_blk_digital_input_init((uint16_t)64U, (uint8_t)2U);

  /* Start for S-Function (sfun_dk5744p_digital_input): '<S3>/GpioIn2' */

  /* DK-0002 SIUL2 Digital Input: initialize before the first output (DP-010) */
  (void)dk_blk_digital_input_init((uint16_t)70U, (uint8_t)2U);

  /* Start for S-Function (sfun_dk5744p_digital_input): '<S3>/GpioIn3' */

  /* DK-0002 SIUL2 Digital Input: initialize before the first output (DP-010) */
  (void)dk_blk_digital_input_init((uint16_t)66U, (uint8_t)2U);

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

  /* End of Start for SubSystem: '<Root>/Rate10ms_Control' */

  /* Start for Atomic SubSystem: '<Root>/Rate20ms_Periph' */
  /* Start for S-Function (sfun_dk5744p_can_receive): '<S7>/Can1Rx' */

  /* DK-0010 FlexCAN Receive: initialize before the first output (DP-010) */
  (void)dk_blk_can_receive_init((uint8_t)1U, (uint32_t)769U, (uint8_t)0U,
    (uint32_t)2047U);

  /* Start for S-Function (sfun_dk5744p_can_transmit): '<S7>/Can1Tx' */

  /* DK-0009 FlexCAN Transmit: initialize before the first output (DP-010) */
  (void)dk_blk_can_transmit_init((uint8_t)1U, (uint32_t)768U, (uint8_t)0U,
    (uint8_t)8U);

  /* Start for Enabled SubSystem: '<S7>/Can1OneShotTx' */
  /* Start for S-Function (sfun_dk5744p_can_transmit): '<S48>/Tx' */

  /* DK-0009 FlexCAN Transmit: initialize before the first output (DP-010) */
  (void)dk_blk_can_transmit_init((uint8_t)1U, (uint32_t)770U, (uint8_t)0U,
    (uint8_t)8U);

  /* End of Start for SubSystem: '<S7>/Can1OneShotTx' */

  /* Start for S-Function (sfun_dk5744p_etimer_capture): '<S7>/Cap0' */

  /* DK-0016 eTimer Capture: initialize before the first output (DP-010) */
  (void)dk_blk_etimer_capture_init((uint8_t)0U, (uint8_t)0U);

  /* Start for S-Function (sfun_dk5744p_etimer_capture): '<S7>/Cap1' */

  /* DK-0016 eTimer Capture: initialize before the first output (DP-010) */
  (void)dk_blk_etimer_capture_init((uint8_t)0U, (uint8_t)1U);

  /* Start for S-Function (sfun_dk5744p_etimer_pwm): '<S7>/Compare0' */

  /* DK-0031 eTimer PWM Output: initialize before the first output (DP-010) */
  (void)dk_blk_etimer_pwm_init((uint8_t)28U, (uint32_t)100U, (uint8_t)0U);

  /* Start for S-Function (sfun_dk5744p_etimer_pwm): '<S7>/Compare1' */

  /* DK-0031 eTimer PWM Output: initialize before the first output (DP-010) */
  (void)dk_blk_etimer_pwm_init((uint8_t)29U, (uint32_t)200U, (uint8_t)0U);

  /* Start for S-Function (sfun_dk5744p_uart_receive): '<S7>/UartRx' */

  /* DK-0012 LINFlexD UART Receive: initialize before the first output (DP-010) */
  (void)dk_blk_uart_receive_init((uint8_t)1U);

  /* Start for S-Function (sfun_dk5744p_uart_transmit): '<S7>/UartTx' */

  /* DK-0011 LINFlexD UART Transmit: initialize before the first output (DP-010) */
  (void)dk_blk_uart_transmit_init((uint8_t)1U);

  /* End of Start for SubSystem: '<Root>/Rate20ms_Periph' */

  /* Start for Atomic SubSystem: '<Root>/Rate100ms_Slow' */
  /* Start for S-Function (sfun_dk5744p_can_transmit): '<S2>/HeartbeatTx' */

  /* DK-0009 FlexCAN Transmit: initialize before the first output (DP-010) */
  (void)dk_blk_can_transmit_init((uint8_t)0U, (uint32_t)256U, (uint8_t)0U,
    (uint8_t)1U);

  /* Start for S-Function (sfun_dk5744p_stm_counter): '<S2>/StmStart' */

  /* DK-0008 STM Free-running Counter: initialize before the first output (DP-010) */
  (void)dk_blk_stm_counter_init();

  /* Start for S-Function (sfun_dk5744p_stm_counter): '<S2>/StmEnd' */

  /* DK-0008 STM Free-running Counter: initialize before the first output (DP-010) */
  (void)dk_blk_stm_counter_init();

  /* End of Start for SubSystem: '<Root>/Rate100ms_Slow' */

  /* Start for Atomic SubSystem: '<Root>/Rate1000ms_Diag' */
  /* Start for S-Function (sfun_dk5744p_rt_profile): '<S1>/Prof0' */

  /* DK-0032 Runtime Task Profile: initialize before the first output (DP-010) */
  (void)dk_blk_rt_profile_init((uint8_t)0U);

  /* Start for S-Function (sfun_dk5744p_rt_profile): '<S1>/Prof1' */

  /* DK-0032 Runtime Task Profile: initialize before the first output (DP-010) */
  (void)dk_blk_rt_profile_init((uint8_t)1U);

  /* Start for S-Function (sfun_dk5744p_rt_profile): '<S1>/Prof2' */

  /* DK-0032 Runtime Task Profile: initialize before the first output (DP-010) */
  (void)dk_blk_rt_profile_init((uint8_t)2U);

  /* Start for S-Function (sfun_dk5744p_rt_profile): '<S1>/Prof3' */

  /* DK-0032 Runtime Task Profile: initialize before the first output (DP-010) */
  (void)dk_blk_rt_profile_init((uint8_t)3U);

  /* Start for S-Function (sfun_dk5744p_rt_profile): '<S1>/Prof4' */

  /* DK-0032 Runtime Task Profile: initialize before the first output (DP-010) */
  (void)dk_blk_rt_profile_init((uint8_t)4U);

  /* Start for S-Function (sfun_dk5744p_rt_profile): '<S1>/Prof5' */

  /* DK-0032 Runtime Task Profile: initialize before the first output (DP-010) */
  (void)dk_blk_rt_profile_init((uint8_t)5U);

  /* Start for S-Function (sfun_dk5744p_rt_profile): '<S1>/Prof6' */

  /* DK-0032 Runtime Task Profile: initialize before the first output (DP-010) */
  (void)dk_blk_rt_profile_init((uint8_t)6U);

  /* Start for S-Function (sfun_dk5744p_watchdog): '<S1>/Watchdog' */

  /* DK-0024 SWT Watchdog: initialize before the first output (DP-010) */
  (void)dk_blk_watchdog_init((uint32_t)2000U);

  /* Start for S-Function (sfun_dk5744p_pit_counter): '<S1>/PitExperiment' */

  /* DK-0007 PIT Channel Counter: initialize before the first output (DP-010) */
  (void)dk_blk_pit_counter_init((uint8_t)1U, (uint32_t)40000000U);

  /* Start for S-Function (sfun_dk5744p_reset_cause): '<S1>/ResetCause' */

  /* DK-0023 Reset Cause: initialize before the first output (DP-010) */
  (void)dk_blk_reset_cause_init();

  /* End of Start for SubSystem: '<Root>/Rate1000ms_Diag' */
  {
    int32_T i;

    /* InitializeConditions for RateTransition: '<Root>/RtDuty1' */
    AgenticMBD_DW.RtDuty1_Buffer0 = 0.0F;

    /* InitializeConditions for RateTransition: '<Root>/RtDuty2' */
    AgenticMBD_DW.RtDuty2_Buffer0 = 0.0F;

    /* InitializeConditions for RateTransition: '<Root>/RtDuty3' */
    AgenticMBD_DW.RtDuty3_Buffer0 = 0.0F;

    /* InitializeConditions for RateTransition: '<Root>/RtHeartbeat' */
    AgenticMBD_DW.RtHeartbeat_Buffer0 = 0U;

    /* SystemInitialize for Atomic SubSystem: '<Root>/Rate1000ms_Diag' */
    /* InitializeConditions for UnitDelay: '<S9>/Output' */
    AgenticMBD_DW.Output_DSTATE_k = 0U;

    /* SystemInitialize for MATLAB Function: '<S1>/StallInject' */
    AgenticMBD_DW.held_not_empty = false;

    /* SystemInitialize for MATLAB Function: '<S1>/WatchdogHealth' */
    for (i = 0; i < 6; i++) {
      AgenticMBD_DW.lastAlive[i] = 0U;
      AgenticMBD_DW.lastMiss[i] = 0U;
    }

    AgenticMBD_DW.started = false;

    /* End of SystemInitialize for MATLAB Function: '<S1>/WatchdogHealth' */

    /* SystemInitialize for MATLAB Function: '<S1>/WdgCount' */
    AgenticMBD_DW.c_e = 0U;

    /* End of SystemInitialize for SubSystem: '<Root>/Rate1000ms_Diag' */

    /* SystemInitialize for Atomic SubSystem: '<Root>/Rate1ms_RgbPwm' */
    /* SystemInitialize for MATLAB Function: '<S5>/SoftPwmRed' */
    AgenticMBD_SoftPwmBlue_Init(&AgenticMBD_DW.sf_SoftPwmRed);

    /* SystemInitialize for MATLAB Function: '<S5>/SoftPwmGreen' */
    AgenticMBD_SoftPwmBlue_Init(&AgenticMBD_DW.sf_SoftPwmGreen);

    /* SystemInitialize for MATLAB Function: '<S5>/SoftPwmBlue' */
    AgenticMBD_SoftPwmBlue_Init(&AgenticMBD_DW.sf_SoftPwmBlue);

    /* End of SystemInitialize for SubSystem: '<Root>/Rate1ms_RgbPwm' */

    /* SystemInitialize for Atomic SubSystem: '<Root>/Rate100ms_Slow' */
    /* InitializeConditions for UnitDelay: '<S16>/Output' */
    AgenticMBD_DW.Output_DSTATE_e = 0U;

    /* SystemInitialize for MATLAB Function: '<S2>/HeartbeatCounter' */
    AgenticMBD_DW.c_j = MAX_uint8_T;

    /* SystemInitialize for MATLAB Function: '<S2>/SlowTiming' */
    AgenticMBD_DW.mx = 0U;

    /* End of SystemInitialize for SubSystem: '<Root>/Rate100ms_Slow' */

    /* SystemInitialize for Atomic SubSystem: '<Root>/Rate10ms_Control' */
    /* InitializeConditions for UnitDelay: '<S24>/Output' */
    AgenticMBD_DW.Output_DSTATE_f = 0U;

    /* SystemInitialize for MATLAB Function: '<S3>/Kalman' */
    AgenticMBD_DW.x = 0.0F;
    AgenticMBD_DW.p = 1.0F;

    /* SystemInitialize for MATLAB Function: '<S3>/RgbControl' */
    AgenticMBD_DW.mode = 0U;
    AgenticMBD_DW.lastCal = 0U;
    AgenticMBD_DW.cnt1 = 0U;
    AgenticMBD_DW.cnt2 = 0U;
    AgenticMBD_DW.st1 = false;
    AgenticMBD_DW.st2 = false;

    /* End of SystemInitialize for SubSystem: '<Root>/Rate10ms_Control' */

    /* SystemInitialize for Atomic SubSystem: '<Root>/Rate1ms_Adc' */
    /* InitializeConditions for UnitDelay: '<S34>/Output' */
    AgenticMBD_DW.Output_DSTATE_i = 0U;

    /* SystemInitialize for MATLAB Function: '<S4>/TraceEnter' */
    AgenticMBD_DW.done_not_empty = false;

    /* SystemInitialize for MATLAB Function: '<S4>/PotBuffer' */
    memset(&AgenticMBD_DW.ring[0], 0, sizeof(uint16_T) << 7U);
    AgenticMBD_DW.head = 0U;

    /* End of SystemInitialize for SubSystem: '<Root>/Rate1ms_Adc' */

    /* SystemInitialize for Atomic SubSystem: '<Root>/Rate20ms_Periph' */
    /* InitializeConditions for UnitDelay: '<S45>/Output' */
    AgenticMBD_DW.Output_DSTATE_c = 0U;

    /* SystemInitialize for MATLAB Function: '<S7>/Can1Logic' */
    AgenticMBD_DW.seq_h = 0U;
    AgenticMBD_DW.n_e = 0U;
    AgenticMBD_DW.txCount = 0U;

    /* SystemInitialize for MATLAB Function: '<S7>/Can1Overflow' */
    AgenticMBD_DW.c = 0U;

    /* SystemInitialize for MATLAB Function: '<S7>/Can1OneShot' */
    AgenticMBD_DW.last = 0U;
    AgenticMBD_DW.c_g = 0U;

    /* SystemInitialize for MATLAB Function: '<S7>/CaptureCalc' */
    AgenticMBD_DW.age[0] = MAX_uint8_T;
    AgenticMBD_DW.age[1] = MAX_uint8_T;

    /* SystemInitialize for MATLAB Function: '<S7>/UartLogic' */
    AgenticMBD_DW.seq = 0U;
    AgenticMBD_DW.n = 0U;

    /* End of SystemInitialize for SubSystem: '<Root>/Rate20ms_Periph' */

    /* SystemInitialize for Atomic SubSystem: '<Root>/Rate5ms_Fast' */
    /* InitializeConditions for UnitDelay: '<S55>/Output' */
    AgenticMBD_DW.Output_DSTATE = 0U;

    /* SystemInitialize for MATLAB Function: '<S8>/FastModel' */
    AgenticMBD_DW.x1 = 0.0F;
    AgenticMBD_DW.x2 = 0.0F;
    AgenticMBD_DW.integ = 0.0F;
    AgenticMBD_DW.prevErr = 0.0F;
    AgenticMBD_DW.plant = 0.0F;

    /* End of SystemInitialize for SubSystem: '<Root>/Rate5ms_Fast' */
  }
}

/* Model terminate function */
void AgenticMBD_terminate(void)
{
  /* (no terminate code required) */
}

/*
 * DevkitBench_data.c
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "DevkitBench".
 *
 * Model version              : 1.1
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Fri Dec 25 12:00:10 2026
 *
 * Target selection: devkit_MPC5744P_tlc.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "DevkitBench.h"

/* Block parameters (default storage) */
P_DevkitBench_T DevkitBench_P = {
  /* Computed Parameter: TmpRTBAtIirPidInport2_InitialCo
   * Referenced by:
   */
  0.0F,

  /* Computed Parameter: DSM_gain_InitialValue
   * Referenced by: '<Root>/DSM_gain'
   */
  1.0F,

  /* Expression: single(0.5)
   * Referenced by: '<S6>/DutyHalf'
   */
  0.5F,

  /* Computed Parameter: TmpRTBAtSlowAlgInport2_InitialC
   * Referenced by:
   */
  0U,

  /* Computed Parameter: DSM_compare_hz_InitialValue
   * Referenced by: '<Root>/DSM_compare_hz'
   */
  { 100U, 200U },

  /* Computed Parameter: DSM_pwm_hz_InitialValue
   * Referenced by: '<Root>/DSM_pwm_hz'
   */
  { 1000U, 2000U, 3000U, 4000U },

  /* Computed Parameter: DSM_workload_InitialValue
   * Referenced by: '<Root>/DSM_workload'
   */
  64U,

  /* Computed Parameter: DSM_pwm_InitialValue
   * Referenced by: '<Root>/DSM_pwm'
   */
  { 100U, 250U, 500U, 750U },

  /* Computed Parameter: TmpRTBAtRgbGpioInport7_InitialC
   * Referenced by:
   */
  false,

  /* Computed Parameter: TmpRTBAtRgbGpioInport8_InitialC
   * Referenced by:
   */
  false,

  /* Computed Parameter: TmpRTBAtRgbGpioInport9_InitialC
   * Referenced by:
   */
  false,

  /* Computed Parameter: TmpRTBAtRgbGpioInport10_Initial
   * Referenced by:
   */
  false,

  /* Computed Parameter: TmpRTBAtRgbGpioInport11_Initial
   * Referenced by:
   */
  false,

  /* Computed Parameter: TmpRTBAtRgbGpioInport12_Initial
   * Referenced by:
   */
  false,

  /* Expression: false
   * Referenced by: '<Root>/TraceAdcState'
   */
  false,

  /* Expression: false
   * Referenced by: '<Root>/TraceControlState'
   */
  false,

  /* Expression: false
   * Referenced by: '<Root>/TraceXcpState'
   */
  false,

  /* Expression: false
   * Referenced by: '<Root>/TraceSlowState'
   */
  false,

  /* Computed Parameter: mode_InitialCondition
   * Referenced by:
   */
  0U,

  /* Computed Parameter: r_InitialCondition
   * Referenced by:
   */
  0U,

  /* Computed Parameter: g_InitialCondition
   * Referenced by:
   */
  0U,

  /* Computed Parameter: b_InitialCondition
   * Referenced by:
   */
  0U,

  /* Computed Parameter: gpio_InitialCondition
   * Referenced by:
   */
  0U,

  /* Computed Parameter: TmpRTBAtControl10msInport2_Init
   * Referenced by:
   */
  0U,

  /* Computed Parameter: DSM_gpio_out_InitialValue
   * Referenced by: '<Root>/DSM_gpio_out'
   */
  0U,

  /* Computed Parameter: DSM_rgb_b_InitialValue
   * Referenced by: '<Root>/DSM_rgb_b'
   */
  0U,

  /* Computed Parameter: DSM_rgb_g_InitialValue
   * Referenced by: '<Root>/DSM_rgb_g'
   */
  0U,

  /* Computed Parameter: DSM_rgb_mode_InitialValue
   * Referenced by: '<Root>/DSM_rgb_mode'
   */
  0U,

  /* Computed Parameter: DSM_rgb_r_InitialValue
   * Referenced by: '<Root>/DSM_rgb_r'
   */
  32U,

  /* Computed Parameter: HbZero_Value
   * Referenced by: '<Root>/HbZero'
   */
  0U
};

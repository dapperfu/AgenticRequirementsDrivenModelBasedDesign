/*
 * AgenticMBD_private.h
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "AgenticMBD".
 *
 * Model version              : 1.1
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Fri Dec 25 09:52:04 2026
 *
 * Target selection: devkit_MPC5744P_tlc.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef AgenticMBD_private_h_
#define AgenticMBD_private_h_
#include "rtwtypes.h"
#include "multiword_types.h"
#include "AgenticMBD.h"
#include "AgenticMBD_types.h"

extern real_T rt_roundd_snf(real_T u);
extern real32_T rt_hypotf_snf(real32_T u0, real32_T u1);
extern void AgenticMBD_SoftPwmBlue_Init(DW_SoftPwmBlue_AgenticMBD_T *localDW);
extern void AgenticMBD_SoftPwmBlue(real32_T rtu_duty, boolean_T *rty_on,
  DW_SoftPwmBlue_AgenticMBD_T *localDW);

#endif                                 /* AgenticMBD_private_h_ */

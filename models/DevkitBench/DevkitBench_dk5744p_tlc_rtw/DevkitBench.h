/*
 * DevkitBench.h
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

#ifndef DevkitBench_h_
#define DevkitBench_h_
#ifndef DevkitBench_COMMON_INCLUDES_
#define DevkitBench_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#include "rt_nonfinite.h"
#include "math.h"
#include "dk_blocks.h"
#endif                                 /* DevkitBench_COMMON_INCLUDES_ */

#include "DevkitBench_types.h"
#include <string.h>

/* Macros for accessing real-time model data structure */
#ifndef rtmCounterLimit
#define rtmCounterLimit(rtm, idx)      ((rtm)->Timing.TaskCounters.cLimit[(idx)])
#endif

#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

#ifndef rtmStepTask
#define rtmStepTask(rtm, idx)          ((rtm)->Timing.TaskCounters.TID[(idx)] == 0)
#endif

#ifndef rtmTaskCounter
#define rtmTaskCounter(rtm, idx)       ((rtm)->Timing.TaskCounters.TID[(idx)])
#endif

/* Block signals (default storage) */
typedef struct {
  uint32_T Cap0_o1;                    /* '<S6>/Cap0' */
  uint32_T Cap1_o1;                    /* '<S6>/Cap1' */
  uint32_T TmpRTBAtSlowAlgInport2;     /* '<S7>/Workload' */
  uint32_T Stm_o1;                     /* '<S7>/Stm' */
  uint32_T Pit_o1;                     /* '<S4>/Pit' */
  uint32_T ResetCause_o1;              /* '<S4>/ResetCause' */
  uint32_T hz;                         /* '<S3>/Duty3' */
  uint32_T hz_a;                       /* '<S3>/Duty2' */
  uint32_T hz_i;                       /* '<S3>/Duty1' */
  uint32_T hz_e;                       /* '<S3>/Duty0' */
  real32_T TmpRTBAtIirPidInport2;      /* '<S5>/Gain' */
  real32_T duty;                       /* '<S3>/Duty3' */
  real32_T duty_d;                     /* '<S3>/Duty2' */
  real32_T duty_e;                     /* '<S3>/Duty1' */
  real32_T duty_i;                     /* '<S3>/Duty0' */
  uint16_T AdcExt0_o1;                 /* '<S1>/AdcExt0' */
  uint16_T AdcExt1_o1;                 /* '<S1>/AdcExt1' */
  uint16_T Pot_o1;                     /* '<S1>/Pot' */
  uint8_T TmpRTBAtControl10msInport2;  /* '<Root>/HbZero' */
  uint8_T TraceAdc;                    /* '<Root>/TraceAdc' */
  uint8_T TraceControl;                /* '<Root>/TraceControl' */
  uint8_T TraceXcp;                    /* '<Root>/TraceXcp' */
  uint8_T Can1Rx_o1[8];                /* '<S6>/Can1Rx' */
  uint8_T Can1Rx_o2;                   /* '<S6>/Can1Rx' */
  uint8_T Can1Rx_o4;                   /* '<S6>/Can1Rx' */
  uint8_T Can1Tx;                      /* '<S6>/Can1Tx' */
  uint8_T Cap0_o3;                     /* '<S6>/Cap0' */
  uint8_T Cap1_o3;                     /* '<S6>/Cap1' */
  uint8_T Compare0;                    /* '<S6>/Compare0' */
  uint8_T Compare1;                    /* '<S6>/Compare1' */
  uint8_T UartRx_o1[8];                /* '<S6>/UartRx' */
  uint8_T UartRx_o2;                   /* '<S6>/UartRx' */
  uint8_T UartRx_o3;                   /* '<S6>/UartRx' */
  uint8_T UartTx_o1;                   /* '<S6>/UartTx' */
  uint8_T UartTx_o2;                   /* '<S6>/UartTx' */
  uint8_T TraceSlow;                   /* '<Root>/TraceSlow' */
  uint8_T Stm_o2;                      /* '<S7>/Stm' */
  uint8_T HbTx;                        /* '<S7>/HbTx' */
  uint8_T data[8];                     /* '<S7>/Heartbeat' */
  uint8_T d[8];                        /* '<S6>/UartPack' */
  uint8_T n;                           /* '<S6>/UartPack' */
  uint8_T d_h[8];                      /* '<S6>/Can1Pack' */
  uint8_T Pit_o2;                      /* '<S4>/Pit' */
  uint8_T ResetCause_o2;               /* '<S4>/ResetCause' */
  uint8_T mode;                        /* '<S3>/Clamp' */
  uint8_T r;                           /* '<S3>/Clamp' */
  uint8_T g;                           /* '<S3>/Clamp' */
  uint8_T b;                           /* '<S3>/Clamp' */
  uint8_T gpio;                        /* '<S3>/Clamp' */
  uint8_T GpioIn0_o2;                  /* '<S3>/GpioIn0' */
  uint8_T GpioIn1_o2;                  /* '<S3>/GpioIn1' */
  uint8_T GpioIn2_o2;                  /* '<S3>/GpioIn2' */
  uint8_T GpioIn3_o2;                  /* '<S3>/GpioIn3' */
  uint8_T GpioOut0;                    /* '<S3>/GpioOut0' */
  uint8_T GpioOut1;                    /* '<S3>/GpioOut1' */
  uint8_T GpioOut2;                    /* '<S3>/GpioOut2' */
  uint8_T GpioOut3;                    /* '<S3>/GpioOut3' */
  uint8_T LedB;                        /* '<S3>/LedB' */
  uint8_T LedG;                        /* '<S3>/LedG' */
  uint8_T LedR;                        /* '<S3>/LedR' */
  uint8_T Pwm0;                        /* '<S3>/Pwm0' */
  uint8_T Pwm1;                        /* '<S3>/Pwm1' */
  uint8_T Pwm2;                        /* '<S3>/Pwm2' */
  uint8_T Pwm3;                        /* '<S3>/Pwm3' */
  uint8_T Sw1_o2;                      /* '<S3>/Sw1' */
  uint8_T Sw2_o2;                      /* '<S3>/Sw2' */
  uint8_T Watchdog;                    /* '<S3>/Watchdog' */
  uint8_T AdcExt0_o2;                  /* '<S1>/AdcExt0' */
  uint8_T AdcExt1_o2;                  /* '<S1>/AdcExt1' */
  uint8_T Pot_o2;                      /* '<S1>/Pot' */
  boolean_T TraceAdcToggle;            /* '<Root>/TraceAdcToggle' */
  boolean_T TraceControlToggle;        /* '<Root>/TraceControlToggle' */
  boolean_T TraceXcpToggle;            /* '<Root>/TraceXcpToggle' */
  boolean_T Can1Rx_o3;                 /* '<S6>/Can1Rx' */
  boolean_T Cap0_o2;                   /* '<S6>/Cap0' */
  boolean_T Cap1_o2;                   /* '<S6>/Cap1' */
  boolean_T TraceSlowToggle;           /* '<Root>/TraceSlowToggle' */
  boolean_T TmpRTBAtRgbGpioInport7;    /* '<S3>/Sw1' */
  boolean_T TmpRTBAtRgbGpioInport8;    /* '<S3>/Sw2' */
  boolean_T TmpRTBAtRgbGpioInport9;    /* '<S3>/GpioIn0' */
  boolean_T TmpRTBAtRgbGpioInport10;   /* '<S3>/GpioIn1' */
  boolean_T TmpRTBAtRgbGpioInport11;   /* '<S3>/GpioIn2' */
  boolean_T TmpRTBAtRgbGpioInport12;   /* '<S3>/GpioIn3' */
  boolean_T GpioIn0_o1;                /* '<S3>/GpioIn0' */
  boolean_T GpioIn1_o1;                /* '<S3>/GpioIn1' */
  boolean_T GpioIn2_o1;                /* '<S3>/GpioIn2' */
  boolean_T GpioIn3_o1;                /* '<S3>/GpioIn3' */
  boolean_T TmpRTBAtRgbGpioOutport5;   /* '<S3>/RgbGpio' */
  boolean_T TmpRTBAtRgbGpioOutport6;   /* '<S3>/RgbGpio' */
  boolean_T TmpRTBAtRgbGpioOutport7;   /* '<S3>/RgbGpio' */
  boolean_T TmpRTBAtRgbGpioOutport8;   /* '<S3>/RgbGpio' */
  boolean_T TmpRTBAtRgbGpioOutport3;   /* '<S3>/RgbGpio' */
  boolean_T TmpRTBAtRgbGpioOutport2;   /* '<S3>/RgbGpio' */
  boolean_T TmpRTBAtRgbGpioOutport1;   /* '<S3>/RgbGpio' */
  boolean_T Sw1_o1;                    /* '<S3>/Sw1' */
  boolean_T Sw2_o1;                    /* '<S3>/Sw2' */
  boolean_T kick;                      /* '<S3>/Healthy' */
} B_DevkitBench_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  real32_T buf[128];                   /* '<S7>/SlowAlg' */
  real32_T TmpRTBAtIirPidInport2_Buffer0;/* synthesized block */
  real32_T z1;                         /* '<S5>/IirPid' */
  real32_T z2;                         /* '<S5>/IirPid' */
  real32_T integ;                      /* '<S5>/IirPid' */
  real32_T prev;                       /* '<S5>/IirPid' */
  real32_T x;                          /* '<S3>/Kalman' */
  real32_T p;                          /* '<S3>/Kalman' */
  real32_T lastGain;                   /* '<S3>/Clamp' */
  real32_T lastGain_e;                 /* '<S2>/Clamp' */
  uint32_T TmpRTBAtSlowAlgInport2_Buffer0;/* synthesized block */
  uint32_T last;                       /* '<S7>/SlowMiss' */
  uint32_T nMiss;                      /* '<S7>/SlowMiss' */
  uint32_T idx;                        /* '<S7>/SlowAlg' */
  uint32_T c;                          /* '<S6>/UartCount' */
  uint32_T c_o;                        /* '<S6>/Can1Count' */
  uint32_T last_l;                     /* '<S4>/Timing' */
  uint32_T slowMax;                    /* '<S4>/Timing' */
  uint32_T slowN;                      /* '<S4>/Timing' */
  uint32_T missN;                      /* '<S4>/Timing' */
  uint32_T lastPwmHz[4];               /* '<S3>/Clamp' */
  uint32_T lastWorkload;               /* '<S3>/Clamp' */
  uint32_T lastCompare[2];             /* '<S3>/Clamp' */
  uint32_T lastPwmHz_f[4];             /* '<S2>/Clamp' */
  uint32_T lastWorkload_j;             /* '<S2>/Clamp' */
  uint32_T lastCompare_l[2];           /* '<S2>/Clamp' */
  uint16_T lastPwm[4];                 /* '<S3>/Clamp' */
  uint16_T lastPwm_c[4];               /* '<S2>/Clamp' */
  boolean_T TraceAdcState_DSTATE;      /* '<Root>/TraceAdcState' */
  boolean_T TraceControlState_DSTATE;  /* '<Root>/TraceControlState' */
  boolean_T TraceXcpState_DSTATE;      /* '<Root>/TraceXcpState' */
  boolean_T TraceSlowState_DSTATE;     /* '<Root>/TraceSlowState' */
  uint8_T TmpRTBAtControl10msInport2_Buff;/* synthesized block */
  uint8_T c_p;                         /* '<S7>/Heartbeat' */
  uint8_T mode_Buffer0;                /* synthesized block */
  uint8_T r_Buffer0;                   /* synthesized block */
  uint8_T g_Buffer0;                   /* synthesized block */
  uint8_T b_Buffer0;                   /* synthesized block */
  uint8_T gpio_Buffer0;                /* synthesized block */
  uint8_T db1;                         /* '<S3>/RgbGpio' */
  uint8_T db2;                         /* '<S3>/RgbGpio' */
  uint8_T step;                        /* '<S3>/RgbGpio' */
  uint8_T lastMode;                    /* '<S3>/Clamp' */
  uint8_T lastGpio;                    /* '<S3>/Clamp' */
  uint8_T lastMode_o;                  /* '<S2>/Clamp' */
  uint8_T lastGpio_k;                  /* '<S2>/Clamp' */
  boolean_T last_not_empty;            /* '<S7>/SlowMiss' */
  boolean_T TmpRTBAtRgbGpioInport7_Buffer0;/* synthesized block */
  boolean_T TmpRTBAtRgbGpioInport8_Buffer0;/* synthesized block */
  boolean_T TmpRTBAtRgbGpioInport9_Buffer0;/* synthesized block */
  boolean_T TmpRTBAtRgbGpioInport10_Buffer0;/* synthesized block */
  boolean_T TmpRTBAtRgbGpioInport11_Buffer0;/* synthesized block */
  boolean_T TmpRTBAtRgbGpioInport12_Buffer0;/* synthesized block */
  boolean_T TmpRTBAtRgbGpioOutport1_Buffer;/* synthesized block */
  boolean_T TmpRTBAtRgbGpioOutport2_Buffer;/* synthesized block */
  boolean_T TmpRTBAtRgbGpioOutport3_Buffer;/* synthesized block */
  boolean_T TmpRTBAtRgbGpioOutport5_Buffer;/* synthesized block */
  boolean_T TmpRTBAtRgbGpioOutport6_Buffer;/* synthesized block */
  boolean_T TmpRTBAtRgbGpioOutport7_Buffer;/* synthesized block */
  boolean_T TmpRTBAtRgbGpioOutport8_Buffer;/* synthesized block */
} DW_DevkitBench_T;

/* Parameters (default storage) */
struct P_DevkitBench_T_ {
  real32_T TmpRTBAtIirPidInport2_InitialCo;
                          /* Computed Parameter: TmpRTBAtIirPidInport2_InitialCo
                           * Referenced by:
                           */
  real32_T DSM_gain_InitialValue;   /* Computed Parameter: DSM_gain_InitialValue
                                     * Referenced by: '<Root>/DSM_gain'
                                     */
  real32_T DutyHalf_Value;             /* Expression: single(0.5)
                                        * Referenced by: '<S6>/DutyHalf'
                                        */
  uint32_T TmpRTBAtSlowAlgInport2_InitialC;
                          /* Computed Parameter: TmpRTBAtSlowAlgInport2_InitialC
                           * Referenced by:
                           */
  uint32_T DSM_compare_hz_InitialValue[2];
                              /* Computed Parameter: DSM_compare_hz_InitialValue
                               * Referenced by: '<Root>/DSM_compare_hz'
                               */
  uint32_T DSM_pwm_hz_InitialValue[4];
                                  /* Computed Parameter: DSM_pwm_hz_InitialValue
                                   * Referenced by: '<Root>/DSM_pwm_hz'
                                   */
  uint32_T DSM_workload_InitialValue;
                                /* Computed Parameter: DSM_workload_InitialValue
                                 * Referenced by: '<Root>/DSM_workload'
                                 */
  uint16_T DSM_pwm_InitialValue[4];  /* Computed Parameter: DSM_pwm_InitialValue
                                      * Referenced by: '<Root>/DSM_pwm'
                                      */
  boolean_T TmpRTBAtRgbGpioInport7_InitialC;
                          /* Computed Parameter: TmpRTBAtRgbGpioInport7_InitialC
                           * Referenced by:
                           */
  boolean_T TmpRTBAtRgbGpioInport8_InitialC;
                          /* Computed Parameter: TmpRTBAtRgbGpioInport8_InitialC
                           * Referenced by:
                           */
  boolean_T TmpRTBAtRgbGpioInport9_InitialC;
                          /* Computed Parameter: TmpRTBAtRgbGpioInport9_InitialC
                           * Referenced by:
                           */
  boolean_T TmpRTBAtRgbGpioInport10_Initial;
                          /* Computed Parameter: TmpRTBAtRgbGpioInport10_Initial
                           * Referenced by:
                           */
  boolean_T TmpRTBAtRgbGpioInport11_Initial;
                          /* Computed Parameter: TmpRTBAtRgbGpioInport11_Initial
                           * Referenced by:
                           */
  boolean_T TmpRTBAtRgbGpioInport12_Initial;
                          /* Computed Parameter: TmpRTBAtRgbGpioInport12_Initial
                           * Referenced by:
                           */
  boolean_T TraceAdcState_InitialCondition;/* Expression: false
                                            * Referenced by: '<Root>/TraceAdcState'
                                            */
  boolean_T TraceControlState_InitialCondit;/* Expression: false
                                             * Referenced by: '<Root>/TraceControlState'
                                             */
  boolean_T TraceXcpState_InitialCondition;/* Expression: false
                                            * Referenced by: '<Root>/TraceXcpState'
                                            */
  boolean_T TraceSlowState_InitialCondition;/* Expression: false
                                             * Referenced by: '<Root>/TraceSlowState'
                                             */
  uint8_T mode_InitialCondition;    /* Computed Parameter: mode_InitialCondition
                                     * Referenced by:
                                     */
  uint8_T r_InitialCondition;          /* Computed Parameter: r_InitialCondition
                                        * Referenced by:
                                        */
  uint8_T g_InitialCondition;          /* Computed Parameter: g_InitialCondition
                                        * Referenced by:
                                        */
  uint8_T b_InitialCondition;          /* Computed Parameter: b_InitialCondition
                                        * Referenced by:
                                        */
  uint8_T gpio_InitialCondition;    /* Computed Parameter: gpio_InitialCondition
                                     * Referenced by:
                                     */
  uint8_T TmpRTBAtControl10msInport2_Init;
                          /* Computed Parameter: TmpRTBAtControl10msInport2_Init
                           * Referenced by:
                           */
  uint8_T DSM_gpio_out_InitialValue;
                                /* Computed Parameter: DSM_gpio_out_InitialValue
                                 * Referenced by: '<Root>/DSM_gpio_out'
                                 */
  uint8_T DSM_rgb_b_InitialValue;  /* Computed Parameter: DSM_rgb_b_InitialValue
                                    * Referenced by: '<Root>/DSM_rgb_b'
                                    */
  uint8_T DSM_rgb_g_InitialValue;  /* Computed Parameter: DSM_rgb_g_InitialValue
                                    * Referenced by: '<Root>/DSM_rgb_g'
                                    */
  uint8_T DSM_rgb_mode_InitialValue;
                                /* Computed Parameter: DSM_rgb_mode_InitialValue
                                 * Referenced by: '<Root>/DSM_rgb_mode'
                                 */
  uint8_T DSM_rgb_r_InitialValue;  /* Computed Parameter: DSM_rgb_r_InitialValue
                                    * Referenced by: '<Root>/DSM_rgb_r'
                                    */
  uint8_T HbZero_Value;                /* Computed Parameter: HbZero_Value
                                        * Referenced by: '<Root>/HbZero'
                                        */
};

/* Real-time Model Data Structure */
struct tag_RTM_DevkitBench_T {
  const char_T *errorStatus;

  /*
   * Timing:
   * The following substructure contains information regarding
   * the timing information for the model.
   */
  struct {
    struct {
      uint16_T TID[6];
      uint16_T cLimit[6];
    } TaskCounters;

    struct {
      uint16_T TID0_1;
      uint16_T TID0_2;
      uint16_T TID0_4;
    } RateInteraction;
  } Timing;
};

/* Block parameters (default storage) */
extern P_DevkitBench_T DevkitBench_P;

/* Block signals (default storage) */
extern B_DevkitBench_T DevkitBench_B;

/* Block states (default storage) */
extern DW_DevkitBench_T DevkitBench_DW;

/*
 * Exported Global Signals
 *
 * Note: Exported global signals are block signals with an exported global
 * storage class designation.  Code generation will declare the memory for
 * these signals and export their symbols.
 *
 */
extern uint32_T slow_overruns;         /* '<S7>/SlowMiss' */
extern uint32_T uart_rx_count;         /* '<S6>/UartCount' */
extern uint32_T capture_hz[2];         /* '<S6>/CaptureHz' */
extern uint32_T capture_permille[2];   /* '<S6>/CaptureHz' */
extern uint32_T can1_rx_count;         /* '<S6>/Can1Count' */
extern uint32_T slow_ticks;            /* '<S4>/Timing' */
extern uint32_T slow_max_ticks;        /* '<S4>/Timing' */
extern uint32_T task_response_us[6];   /* '<S4>/Timing' */
extern uint32_T task_max_us[6];        /* '<S4>/Timing' */
extern uint32_T task_deadline_miss[6]; /* '<S4>/Timing' */
extern uint32_T task_stack_high_water[6];/* '<S4>/Timing' */
extern real32_T algorithm_out;         /* '<S5>/IirPid' */
extern real32_T task_cpu_utilization[6];/* '<S4>/Timing' */
extern int32_T task_jitter_us[6];      /* '<S4>/Timing' */
extern uint16_T pot_raw;               /* '<S1>/PackAdc' */
extern uint16_T adc_ext[2];            /* '<S1>/PackAdc' */
extern uint8_T heartbeat;              /* '<S7>/Heartbeat' */
extern uint8_T gpio_in;                /* '<S3>/RgbGpio' */

/*
 * Exported States
 *
 * Note: Exported states are block states with an exported global
 * storage class designation.  Code generation will declare the memory for these
 * states and exports their symbols.
 *
 */
extern real32_T gain;                  /* '<Root>/DSM_gain' */
extern uint32_T compare_hz[2];         /* '<Root>/DSM_compare_hz' */
extern uint32_T pwm_hz[4];             /* '<Root>/DSM_pwm_hz' */
extern uint32_T workload;              /* '<Root>/DSM_workload' */
extern uint16_T pwm[4];                /* '<Root>/DSM_pwm' */
extern uint8_T gpio_out;               /* '<Root>/DSM_gpio_out' */
extern uint8_T rgb_b;                  /* '<Root>/DSM_rgb_b' */
extern uint8_T rgb_g;                  /* '<Root>/DSM_rgb_g' */
extern uint8_T rgb_mode;               /* '<Root>/DSM_rgb_mode' */
extern uint8_T rgb_r;                  /* '<Root>/DSM_rgb_r' */

/* Model entry point functions */
extern void DevkitBench_initialize(void);
extern void DevkitBench_step0(void);   /* Sample time: [0.001s, 0.0s] */
extern void DevkitBench_step1(void);   /* Sample time: [0.005s, 0.0s] */
extern void DevkitBench_step2(void);   /* Sample time: [0.01s, 0.0s] */
extern void DevkitBench_step3(void);   /* Sample time: [0.02s, 0.0s] */
extern void DevkitBench_step4(void);   /* Sample time: [0.1s, 0.0s] */
extern void DevkitBench_step5(void);   /* Sample time: [1.0s, 0.0s] */
extern void DevkitBench_terminate(void);

/* Real-time Model object */
extern RT_MODEL_DevkitBench_T *const DevkitBench_M;

/*-
 * The generated code includes comments that allow you to trace directly
 * back to the appropriate location in the model.  The basic format
 * is <system>/block_name, where system is the system number (uniquely
 * assigned by Simulink) and block_name is the name of the block.
 *
 * Use the MATLAB hilite_system command to trace the generated code back
 * to the model.  For example,
 *
 * hilite_system('<S3>')    - opens system 3
 * hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'DevkitBench'
 * '<S1>'   : 'DevkitBench/Adc1ms'
 * '<S2>'   : 'DevkitBench/Clamp1ms'
 * '<S3>'   : 'DevkitBench/Control10ms'
 * '<S4>'   : 'DevkitBench/Diag1000ms'
 * '<S5>'   : 'DevkitBench/Fast5ms'
 * '<S6>'   : 'DevkitBench/Periph20ms'
 * '<S7>'   : 'DevkitBench/Slow100ms'
 * '<S8>'   : 'DevkitBench/Adc1ms/PackAdc'
 * '<S9>'   : 'DevkitBench/Clamp1ms/Clamp'
 * '<S10>'  : 'DevkitBench/Control10ms/Clamp'
 * '<S11>'  : 'DevkitBench/Control10ms/Duty0'
 * '<S12>'  : 'DevkitBench/Control10ms/Duty1'
 * '<S13>'  : 'DevkitBench/Control10ms/Duty2'
 * '<S14>'  : 'DevkitBench/Control10ms/Duty3'
 * '<S15>'  : 'DevkitBench/Control10ms/Healthy'
 * '<S16>'  : 'DevkitBench/Control10ms/Kalman'
 * '<S17>'  : 'DevkitBench/Control10ms/RgbGpio'
 * '<S18>'  : 'DevkitBench/Diag1000ms/Timing'
 * '<S19>'  : 'DevkitBench/Fast5ms/IirPid'
 * '<S20>'  : 'DevkitBench/Periph20ms/Can1Count'
 * '<S21>'  : 'DevkitBench/Periph20ms/Can1Pack'
 * '<S22>'  : 'DevkitBench/Periph20ms/CaptureHz'
 * '<S23>'  : 'DevkitBench/Periph20ms/UartCount'
 * '<S24>'  : 'DevkitBench/Periph20ms/UartPack'
 * '<S25>'  : 'DevkitBench/Slow100ms/Heartbeat'
 * '<S26>'  : 'DevkitBench/Slow100ms/SlowAlg'
 * '<S27>'  : 'DevkitBench/Slow100ms/SlowMiss'
 */
#endif                                 /* DevkitBench_h_ */

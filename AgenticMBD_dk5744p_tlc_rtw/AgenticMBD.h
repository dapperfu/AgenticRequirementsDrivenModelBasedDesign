/*
 * AgenticMBD.h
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

#ifndef AgenticMBD_h_
#define AgenticMBD_h_
#ifndef AgenticMBD_COMMON_INCLUDES_
#define AgenticMBD_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#include "rt_nonfinite.h"
#include "math.h"
#include "dk_blocks.h"
#endif                                 /* AgenticMBD_COMMON_INCLUDES_ */

#include "AgenticMBD_types.h"
#include "rtGetNaN.h"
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

/* Block states (default storage) for system '<S5>/SoftPwmBlue' */
typedef struct {
  real32_T acc;                        /* '<S5>/SoftPwmBlue' */
} DW_SoftPwmBlue_AgenticMBD_T;

/* Block signals (default storage) */
typedef struct {
  creal32_T y[128];
  real32_T x[128];
  uint32_T Cap0_o1;                    /* '<S7>/Cap0' */
  uint32_T Cap0_o2;                    /* '<S7>/Cap0' */
  uint32_T Cap1_o1;                    /* '<S7>/Cap1' */
  uint32_T Cap1_o2;                    /* '<S7>/Cap1' */
  uint32_T hz0;                        /* '<S7>/CompareCal' */
  uint32_T hz1;                        /* '<S7>/CompareCal' */
  uint32_T hz[4];                      /* '<S3>/PwmCal' */
  uint32_T StmStart_o1;                /* '<S2>/StmStart' */
  uint32_T ProfCat[42];                /* '<S1>/ProfCat' */
  uint32_T PitExperiment_o1;           /* '<S1>/PitExperiment' */
  real32_T RtDuty1;                    /* '<Root>/RtDuty1' */
  real32_T RtDuty2;                    /* '<Root>/RtDuty2' */
  real32_T RtDuty3;                    /* '<Root>/RtDuty3' */
  real32_T duty;                       /* '<S7>/CompareCal' */
  real32_T duty_n[4];                  /* '<S3>/PwmCal' */
  uint16_T AdcExt0_o1;                 /* '<S4>/AdcExt0' */
  uint16_T AdcExt1_o1;                 /* '<S4>/AdcExt1' */
  uint8_T RtHeartbeat;                 /* '<Root>/RtHeartbeat' */
  uint8_T Can1RxApp[8];                /* '<S7>/Can1Rx' */
  uint8_T Can1Rx_o2;                   /* '<S7>/Can1Rx' */
  uint8_T Can1Rx_o4;                   /* '<S7>/Can1Rx' */
  uint8_T Can1Tx;                      /* '<S7>/Can1Tx' */
  uint8_T Cap0_o4;                     /* '<S7>/Cap0' */
  uint8_T Cap1_o4;                     /* '<S7>/Cap1' */
  uint8_T Compare0;                    /* '<S7>/Compare0' */
  uint8_T Compare1;                    /* '<S7>/Compare1' */
  uint8_T UartRx_o1[8];                /* '<S7>/UartRx' */
  uint8_T UartRx_o2;                   /* '<S7>/UartRx' */
  uint8_T UartRx_o3;                   /* '<S7>/UartRx' */
  uint8_T UartTx_o1;                   /* '<S7>/UartTx' */
  uint8_T UartTx_o2;                   /* '<S7>/UartTx' */
  uint8_T tx[8];                       /* '<S7>/UartLogic' */
  uint8_T len;                         /* '<S7>/UartLogic' */
  uint8_T Tx;                          /* '<S48>/Tx' */
  uint8_T tx_a[8];                     /* '<S7>/Can1OneShot' */
  uint8_T tx_m[8];                     /* '<S7>/Can1Logic' */
  uint8_T LedRed;                      /* '<S5>/LedRed' */
  uint8_T LedGreen;                    /* '<S5>/LedGreen' */
  uint8_T LedBlue;                     /* '<S5>/LedBlue' */
  uint8_T Pot_o2;                      /* '<S4>/Pot' */
  uint8_T AdcExt0_o2;                  /* '<S4>/AdcExt0' */
  uint8_T AdcExt1_o2;                  /* '<S4>/AdcExt1' */
  uint8_T Sw1_o2;                      /* '<S3>/Sw1' */
  uint8_T Sw2_o2;                      /* '<S3>/Sw2' */
  uint8_T Pwm0;                        /* '<S3>/Pwm0' */
  uint8_T Pwm1;                        /* '<S3>/Pwm1' */
  uint8_T Pwm2;                        /* '<S3>/Pwm2' */
  uint8_T Pwm3;                        /* '<S3>/Pwm3' */
  uint8_T GpioIn0_o2;                  /* '<S3>/GpioIn0' */
  uint8_T GpioIn1_o2;                  /* '<S3>/GpioIn1' */
  uint8_T GpioIn2_o2;                  /* '<S3>/GpioIn2' */
  uint8_T GpioIn3_o2;                  /* '<S3>/GpioIn3' */
  uint8_T GpioOut0;                    /* '<S3>/GpioOut0' */
  uint8_T GpioOut1;                    /* '<S3>/GpioOut1' */
  uint8_T GpioOut2;                    /* '<S3>/GpioOut2' */
  uint8_T GpioOut3;                    /* '<S3>/GpioOut3' */
  uint8_T Heartbeat[8];
  uint8_T HeartbeatTx;                 /* '<S2>/HeartbeatTx' */
  uint8_T StmStart_o2;                 /* '<S2>/StmStart' */
  uint8_T StmEnd_o2;                   /* '<S2>/StmEnd' */
  uint8_T Prof0_o2;                    /* '<S1>/Prof0' */
  uint8_T Prof1_o2;                    /* '<S1>/Prof1' */
  uint8_T Prof2_o2;                    /* '<S1>/Prof2' */
  uint8_T Prof3_o2;                    /* '<S1>/Prof3' */
  uint8_T Prof4_o2;                    /* '<S1>/Prof4' */
  uint8_T Prof5_o2;                    /* '<S1>/Prof5' */
  uint8_T Prof6_o2;                    /* '<S1>/Prof6' */
  uint8_T Watchdog;                    /* '<S1>/Watchdog' */
  uint8_T PitExperiment_o2;            /* '<S1>/PitExperiment' */
  uint8_T ResetCause_o2;               /* '<S1>/ResetCause' */
  boolean_T Can1Rx_o3;                 /* '<S7>/Can1Rx' */
  boolean_T Cap0_o3;                   /* '<S7>/Cap0' */
  boolean_T Cap1_o3;                   /* '<S7>/Cap1' */
  boolean_T on;                        /* '<S5>/SoftPwmRed' */
  boolean_T on_m;                      /* '<S5>/SoftPwmGreen' */
  boolean_T on_h;                      /* '<S5>/SoftPwmBlue' */
  boolean_T Sw1_o1;                    /* '<S3>/Sw1' */
  boolean_T Sw2_o1;                    /* '<S3>/Sw2' */
  boolean_T GpioIn0_o1;                /* '<S3>/GpioIn0' */
  boolean_T GpioIn1_o1;                /* '<S3>/GpioIn1' */
  boolean_T GpioIn2_o1;                /* '<S3>/GpioIn2' */
  boolean_T GpioIn3_o1;                /* '<S3>/GpioIn3' */
  boolean_T o0;                        /* '<S3>/GpioUnpack' */
  boolean_T o1;                        /* '<S3>/GpioUnpack' */
  boolean_T o2;                        /* '<S3>/GpioUnpack' */
  boolean_T o3;                        /* '<S3>/GpioUnpack' */
  boolean_T kick;                      /* '<S1>/WatchdogHealth' */
} B_AgenticMBD_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  uint32_T Output_DSTATE;              /* '<S55>/Output' */
  uint32_T Output_DSTATE_c;            /* '<S45>/Output' */
  uint32_T Output_DSTATE_i;            /* '<S34>/Output' */
  uint32_T Output_DSTATE_f;            /* '<S24>/Output' */
  uint32_T Output_DSTATE_e;            /* '<S16>/Output' */
  uint32_T Output_DSTATE_k;            /* '<S9>/Output' */
  real32_T RtDuty1_Buffer0;            /* '<Root>/RtDuty1' */
  real32_T RtDuty2_Buffer0;            /* '<Root>/RtDuty2' */
  real32_T RtDuty3_Buffer0;            /* '<Root>/RtDuty3' */
  real32_T x1;                         /* '<S8>/FastModel' */
  real32_T x2;                         /* '<S8>/FastModel' */
  real32_T integ;                      /* '<S8>/FastModel' */
  real32_T prevErr;                    /* '<S8>/FastModel' */
  real32_T plant;                      /* '<S8>/FastModel' */
  real32_T x;                          /* '<S3>/Kalman' */
  real32_T p;                          /* '<S3>/Kalman' */
  uint32_T RtAlive0_Buffer;            /* '<Root>/RtAlive0' */
  uint32_T RtAlive1_Buffer;            /* '<Root>/RtAlive1' */
  uint32_T RtAlive2_Buffer;            /* '<Root>/RtAlive2' */
  uint32_T RtAlive3_Buffer;            /* '<Root>/RtAlive3' */
  uint32_T RtAlive4_Buffer;            /* '<Root>/RtAlive4' */
  uint32_T n;                          /* '<S7>/UartLogic' */
  uint32_T c;                          /* '<S7>/Can1Overflow' */
  uint32_T c_g;                        /* '<S7>/Can1OneShot' */
  uint32_T n_e;                        /* '<S7>/Can1Logic' */
  uint32_T txCount;                    /* '<S7>/Can1Logic' */
  uint32_T head;                       /* '<S4>/PotBuffer' */
  uint32_T mx;                         /* '<S2>/SlowTiming' */
  uint32_T c_e;                        /* '<S1>/WdgCount' */
  uint32_T lastAlive[6];               /* '<S1>/WatchdogHealth' */
  uint32_T lastMiss[6];                /* '<S1>/WatchdogHealth' */
  uint32_T held[6];                    /* '<S1>/StallInject' */
  uint16_T RtPotBuf_Buffer[128];       /* '<Root>/RtPotBuf' */
  uint16_T RtPotControl_Buffer;        /* '<Root>/RtPotControl' */
  uint16_T RtPotFast_Buffer;           /* '<Root>/RtPotFast' */
  uint16_T RtPotSlow_Buffer;           /* '<Root>/RtPotSlow' */
  uint16_T ring[128];                  /* '<S4>/PotBuffer' */
  uint8_T RtHeartbeat_Buffer0;         /* '<Root>/RtHeartbeat' */
  uint8_T seq;                         /* '<S7>/UartLogic' */
  uint8_T age[2];                      /* '<S7>/CaptureCalc' */
  uint8_T last;                        /* '<S7>/Can1OneShot' */
  uint8_T seq_h;                       /* '<S7>/Can1Logic' */
  uint8_T mode;                        /* '<S3>/RgbControl' */
  uint8_T lastCal;                     /* '<S3>/RgbControl' */
  uint8_T cnt1;                        /* '<S3>/RgbControl' */
  uint8_T cnt2;                        /* '<S3>/RgbControl' */
  uint8_T c_j;                         /* '<S2>/HeartbeatCounter' */
  boolean_T done_not_empty;            /* '<S4>/TraceEnter' */
  boolean_T st1;                       /* '<S3>/RgbControl' */
  boolean_T st2;                       /* '<S3>/RgbControl' */
  boolean_T started;                   /* '<S1>/WatchdogHealth' */
  boolean_T held_not_empty;            /* '<S1>/StallInject' */
  DW_SoftPwmBlue_AgenticMBD_T sf_SoftPwmRed;/* '<S5>/SoftPwmRed' */
  DW_SoftPwmBlue_AgenticMBD_T sf_SoftPwmGreen;/* '<S5>/SoftPwmGreen' */
  DW_SoftPwmBlue_AgenticMBD_T sf_SoftPwmBlue;/* '<S5>/SoftPwmBlue' */
} DW_AgenticMBD_T;

/* Real-time Model Data Structure */
struct tag_RTM_AgenticMBD_T {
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
      uint16_T TID0_5;
      uint16_T TID1_5;
      uint16_T TID2_4;
      uint16_T TID2_5;
      uint16_T TID3_5;
      uint16_T TID4_5;
    } RateInteraction;
  } Timing;
};

/* Block signals (default storage) */
extern B_AgenticMBD_T AgenticMBD_B;

/* Block states (default storage) */
extern DW_AgenticMBD_T AgenticMBD_DW;

/*
 * Exported Global Signals
 *
 * Note: Exported global signals are block signals with an exported global
 * storage class designation.  Code generation will declare the memory for
 * these signals and export their symbols.
 *
 */
extern uint32_T uart_rx_count;         /* '<S7>/UartLogic' */
extern uint32_T capture_hz[2];         /* '<S7>/CaptureCalc' */
extern uint32_T capture_permille[2];   /* '<S7>/CaptureCalc' */
extern uint32_T can1_rx_overflow;      /* '<S7>/Can1Overflow' */
extern uint32_T can1_tx_oneshot_count; /* '<S7>/Can1OneShot' */
extern uint32_T can1_rx_count;         /* '<S7>/Can1Logic' */
extern uint32_T can1_tx_count;         /* '<S7>/Can1Logic' */
extern uint32_T stm_now;               /* '<S2>/StmEnd' */
extern uint32_T slow_ticks;            /* '<S2>/SlowTiming' */
extern uint32_T slow_max_ticks;        /* '<S2>/SlowTiming' */
extern uint32_T fft_peak_bin;          /* '<S2>/SlowModel' */
extern uint32_T reset_cause;           /* '<S1>/ResetCause' */
extern uint32_T wdg_service_count;     /* '<S1>/WdgCount' */
extern uint32_T task_response_us[7];   /* '<S1>/ProfileSplit' */
extern uint32_T task_max_us[7];        /* '<S1>/ProfileSplit' */
extern uint32_T task_deadline_miss[7]; /* '<S1>/ProfileSplit' */
extern uint32_T task_jitter_us[7];     /* '<S1>/ProfileSplit' */
extern uint32_T task_cpu_utilization[7];/* '<S1>/ProfileSplit' */
extern uint32_T task_stack_high_water[7];/* '<S1>/ProfileSplit' */
extern uint32_T slow_overruns;         /* '<S1>/ProfileSplit' */
extern real32_T algorithm_out;         /* '<S8>/FastModel' */
extern real32_T alg_iir_out;           /* '<S8>/FastModel' */
extern real32_T pot_norm;              /* '<S3>/RgbControl' */
extern real32_T kalman_est;            /* '<S3>/Kalman' */
extern real32_T alg_solver_out;        /* '<S2>/SlowModel' */
extern uint16_T pot_raw;               /* '<S4>/Pot' */
extern uint16_T adc_ext[2];            /* '<S4>/AdcCopy' */
extern uint8_T capture_valid[2];       /* '<S7>/CaptureCalc' */
extern uint8_T rgb_active;             /* '<S3>/RgbControl' */
extern uint8_T rgb_out[3];             /* '<S3>/RgbControl' */
extern uint8_T gpio_in;                /* '<S3>/GpioPack' */
extern uint8_T heartbeat;              /* '<S2>/HeartbeatCounter' */
extern uint8_T init_done;              /* '<S1>/WdgCount' */

/*
 * Exported Global Parameters
 *
 * Note: Exported global parameters are tunable parameters with an exported
 * global storage class designation.  Code generation will declare the memory for
 * these parameters and exports their symbols.
 *
 */
extern real32_T cal_pot_override;      /* Variable: cal_pot_override
                                        * Referenced by:
                                        *   '<S2>/SlowModel'
                                        *   '<S3>/Kalman'
                                        *   '<S3>/RgbControl'
                                        *   '<S8>/FastModel'
                                        */
extern real32_T gain;                  /* Variable: gain
                                        * Referenced by: '<S8>/FastModel'
                                        */
extern uint32_T compare_hz[2];         /* Variable: compare_hz
                                        * Referenced by: '<S7>/CompareCal'
                                        */
extern uint32_T pwm_hz[4];             /* Variable: pwm_hz
                                        * Referenced by: '<S3>/PwmCal'
                                        */
extern uint32_T workload;              /* Variable: workload
                                        * Referenced by: '<S2>/SlowModel'
                                        */
extern uint16_T pwm[4];                /* Variable: pwm
                                        * Referenced by: '<S3>/PwmCal'
                                        */
extern uint8_T cal_can1_tx_request;    /* Variable: cal_can1_tx_request
                                        * Referenced by: '<S7>/Can1OneShot'
                                        */
extern uint8_T cal_pot_override_en;    /* Variable: cal_pot_override_en
                                        * Referenced by:
                                        *   '<S2>/SlowModel'
                                        *   '<S3>/Kalman'
                                        *   '<S3>/RgbControl'
                                        *   '<S8>/FastModel'
                                        */
extern uint8_T cal_stall_task;         /* Variable: cal_stall_task
                                        * Referenced by: '<S1>/StallInject'
                                        */
extern uint8_T gpio_out;               /* Variable: gpio_out
                                        * Referenced by: '<S3>/GpioUnpack'
                                        */
extern uint8_T rgb_b;                  /* Variable: rgb_b
                                        * Referenced by: '<S3>/RgbControl'
                                        */
extern uint8_T rgb_g;                  /* Variable: rgb_g
                                        * Referenced by: '<S3>/RgbControl'
                                        */
extern uint8_T rgb_mode;               /* Variable: rgb_mode
                                        * Referenced by: '<S3>/RgbControl'
                                        */
extern uint8_T rgb_r;                  /* Variable: rgb_r
                                        * Referenced by: '<S3>/RgbControl'
                                        */

/* Model entry point functions */
extern void AgenticMBD_initialize(void);
extern void AgenticMBD_step0(void);    /* Sample time: [0.001s, 0.0s] */
extern void AgenticMBD_step1(void);    /* Sample time: [0.005s, 0.0s] */
extern void AgenticMBD_step2(void);    /* Sample time: [0.01s, 0.0s] */
extern void AgenticMBD_step3(void);    /* Sample time: [0.02s, 0.0s] */
extern void AgenticMBD_step4(void);    /* Sample time: [0.1s, 0.0s] */
extern void AgenticMBD_step5(void);    /* Sample time: [1.0s, 0.0s] */
extern void AgenticMBD_terminate(void);

/* Real-time Model object */
extern RT_MODEL_AgenticMBD_T *const AgenticMBD_M;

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
 * '<Root>' : 'AgenticMBD'
 * '<S1>'   : 'AgenticMBD/Rate1000ms_Diag'
 * '<S2>'   : 'AgenticMBD/Rate100ms_Slow'
 * '<S3>'   : 'AgenticMBD/Rate10ms_Control'
 * '<S4>'   : 'AgenticMBD/Rate1ms_Adc'
 * '<S5>'   : 'AgenticMBD/Rate1ms_RgbPwm'
 * '<S6>'   : 'AgenticMBD/Rate1ms_Xcp'
 * '<S7>'   : 'AgenticMBD/Rate20ms_Periph'
 * '<S8>'   : 'AgenticMBD/Rate5ms_Fast'
 * '<S9>'   : 'AgenticMBD/Rate1000ms_Diag/AliveCounter'
 * '<S10>'  : 'AgenticMBD/Rate1000ms_Diag/ProfileSplit'
 * '<S11>'  : 'AgenticMBD/Rate1000ms_Diag/StallInject'
 * '<S12>'  : 'AgenticMBD/Rate1000ms_Diag/WatchdogHealth'
 * '<S13>'  : 'AgenticMBD/Rate1000ms_Diag/WdgCount'
 * '<S14>'  : 'AgenticMBD/Rate1000ms_Diag/AliveCounter/Increment Real World'
 * '<S15>'  : 'AgenticMBD/Rate1000ms_Diag/AliveCounter/Wrap To Zero'
 * '<S16>'  : 'AgenticMBD/Rate100ms_Slow/AliveCounter'
 * '<S17>'  : 'AgenticMBD/Rate100ms_Slow/HeartbeatCounter'
 * '<S18>'  : 'AgenticMBD/Rate100ms_Slow/SlowModel'
 * '<S19>'  : 'AgenticMBD/Rate100ms_Slow/SlowTiming'
 * '<S20>'  : 'AgenticMBD/Rate100ms_Slow/TraceEnter'
 * '<S21>'  : 'AgenticMBD/Rate100ms_Slow/TraceExit'
 * '<S22>'  : 'AgenticMBD/Rate100ms_Slow/AliveCounter/Increment Real World'
 * '<S23>'  : 'AgenticMBD/Rate100ms_Slow/AliveCounter/Wrap To Zero'
 * '<S24>'  : 'AgenticMBD/Rate10ms_Control/AliveCounter'
 * '<S25>'  : 'AgenticMBD/Rate10ms_Control/GpioPack'
 * '<S26>'  : 'AgenticMBD/Rate10ms_Control/GpioUnpack'
 * '<S27>'  : 'AgenticMBD/Rate10ms_Control/Kalman'
 * '<S28>'  : 'AgenticMBD/Rate10ms_Control/PwmCal'
 * '<S29>'  : 'AgenticMBD/Rate10ms_Control/RgbControl'
 * '<S30>'  : 'AgenticMBD/Rate10ms_Control/TraceEnter'
 * '<S31>'  : 'AgenticMBD/Rate10ms_Control/TraceExit'
 * '<S32>'  : 'AgenticMBD/Rate10ms_Control/AliveCounter/Increment Real World'
 * '<S33>'  : 'AgenticMBD/Rate10ms_Control/AliveCounter/Wrap To Zero'
 * '<S34>'  : 'AgenticMBD/Rate1ms_Adc/AliveCounter'
 * '<S35>'  : 'AgenticMBD/Rate1ms_Adc/PotBuffer'
 * '<S36>'  : 'AgenticMBD/Rate1ms_Adc/TraceEnter'
 * '<S37>'  : 'AgenticMBD/Rate1ms_Adc/TraceExit'
 * '<S38>'  : 'AgenticMBD/Rate1ms_Adc/AliveCounter/Increment Real World'
 * '<S39>'  : 'AgenticMBD/Rate1ms_Adc/AliveCounter/Wrap To Zero'
 * '<S40>'  : 'AgenticMBD/Rate1ms_RgbPwm/SoftPwmBlue'
 * '<S41>'  : 'AgenticMBD/Rate1ms_RgbPwm/SoftPwmGreen'
 * '<S42>'  : 'AgenticMBD/Rate1ms_RgbPwm/SoftPwmRed'
 * '<S43>'  : 'AgenticMBD/Rate1ms_Xcp/TraceEnter'
 * '<S44>'  : 'AgenticMBD/Rate1ms_Xcp/TraceExit'
 * '<S45>'  : 'AgenticMBD/Rate20ms_Periph/AliveCounter'
 * '<S46>'  : 'AgenticMBD/Rate20ms_Periph/Can1Logic'
 * '<S47>'  : 'AgenticMBD/Rate20ms_Periph/Can1OneShot'
 * '<S48>'  : 'AgenticMBD/Rate20ms_Periph/Can1OneShotTx'
 * '<S49>'  : 'AgenticMBD/Rate20ms_Periph/Can1Overflow'
 * '<S50>'  : 'AgenticMBD/Rate20ms_Periph/CaptureCalc'
 * '<S51>'  : 'AgenticMBD/Rate20ms_Periph/CompareCal'
 * '<S52>'  : 'AgenticMBD/Rate20ms_Periph/UartLogic'
 * '<S53>'  : 'AgenticMBD/Rate20ms_Periph/AliveCounter/Increment Real World'
 * '<S54>'  : 'AgenticMBD/Rate20ms_Periph/AliveCounter/Wrap To Zero'
 * '<S55>'  : 'AgenticMBD/Rate5ms_Fast/AliveCounter'
 * '<S56>'  : 'AgenticMBD/Rate5ms_Fast/FastModel'
 * '<S57>'  : 'AgenticMBD/Rate5ms_Fast/AliveCounter/Increment Real World'
 * '<S58>'  : 'AgenticMBD/Rate5ms_Fast/AliveCounter/Wrap To Zero'
 */
#endif                                 /* AgenticMBD_h_ */

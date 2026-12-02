/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: Controller.h
 *
 * Code generated for Simulink model 'Controller'.
 *
 * Model version                  : 2.484
 * Simulink Coder version         : 26.1 (R2026a) 20-Nov-2025
 * C/C++ source code generated on : Wed Dec  2 09:55:27 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex-M
 * Code generation objectives:
 *    1. Execution efficiency
 *    2. RAM efficiency
 * Validation result: Not run
 */

#ifndef Controller_h_
#define Controller_h_
#ifndef Controller_COMMON_INCLUDES_
#define Controller_COMMON_INCLUDES_
#include <stdbool.h>
#include <stdint.h>
#include "math.h"
#endif                                 /* Controller_COMMON_INCLUDES_ */

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

#define Controller_M                   (rtM)

/* Forward declaration for rtModel */
typedef struct tag_RTM RT_MODEL;

/* Block signals and states (default storage) for system '<Root>' */
typedef struct {
  float x[3];                          /* '<S4>/Kalman Filter' */
  float P_h[9];                        /* '<S4>/Kalman Filter' */
  float A[9];
  float A_m[9];
  float A_c[9];
  float K[3];
  float fv[3];
  float DiscreteTransferFcn_states;    /* '<S1>/Discrete Transfer Fcn' */
  float Filter_DSTATE;                 /* '<S90>/Filter' */
  float Filter_DSTATE_f;               /* '<S38>/Filter' */
  float z_prev;                        /* '<S4>/Kalman Filter' */
  float roll_prev;                     /* '<S4>/AHRS_Complementary_Filter' */
  float pitch_prev;                    /* '<S4>/AHRS_Complementary_Filter' */
  float yaw_prev;                      /* '<S4>/AHRS_Complementary_Filter' */
  float roll_acc_est;
  float pitch_acc_est;
  float cphi_p;
  bool yaw_prev_not_empty;             /* '<S4>/AHRS_Complementary_Filter' */
  bool init_done_not_empty;            /* '<S4>/AHRS_Complementary_Filter' */
} DW;

/* External inputs (root inport signals with default storage) */
typedef struct {
  float des_Altitude;                  /* '<Root>/des_Altitude' */
  float des_Roll;                      /* '<Root>/des_Roll' */
  float des_Pitch;                     /* '<Root>/des_Pitch' */
  float des_Yaw;                       /* '<Root>/des_Yaw' */
  float meas_Roll;                     /* '<Root>/meas_Roll_rate' */
  float meas_Pitch;                    /* '<Root>/meas_Pitch_rate' */
  float meas_Yawl;                     /* '<Root>/meas_Yaw_rate' */
  float meas_Z_baro;                   /* '<Root>/meas_Z_baro' */
  float meas_accel_X;                  /* '<Root>/meas_X_accel' */
  float meas_accel_Y;                  /* '<Root>/meas_Y_accel' */
  float meas_accel_Z;                  /* '<Root>/meas_Z_accel' */
  float meas_X_magneto;                /* '<Root>/meas_X_magneto' */
  float meas_Y_magneto;                /* '<Root>/meas_Y_magneto' */
  float meas_Z_magneto;                /* '<Root>/meas_Z_magneto' */
} ExtU;

/* External outputs (root outports fed by signals with default storage) */
typedef struct {
  float Thrust;                        /* '<Root>/Thrust' */
  float Roll;                          /* '<Root>/Roll' */
  float Pitch;                         /* '<Root>/Pitch' */
  float Yaw;                           /* '<Root>/Yaw' */
} ExtY;

/* Real-time Model Data Structure */
struct tag_RTM {
  const char * volatile errorStatus;
};

/* Block signals and states (default storage) */
extern DW rtDW;

/* External inputs (root inport signals with default storage) */
extern ExtU rtU;

/* External outputs (root outports fed by signals with default storage) */
extern ExtY rtY;

/* Model entry point functions */
extern void Controller_initialize(void);
extern void Controller_step(void);

/* Real-time Model object */
extern RT_MODEL *const rtM;

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<S1>/Scope' : Unused code path elimination
 */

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
 * '<Root>' : 'Controller'
 * '<S1>'   : 'Controller/Controller'
 * '<S2>'   : 'Controller/Controller/Altitude Controller'
 * '<S3>'   : 'Controller/Controller/Attitude Controller'
 * '<S4>'   : 'Controller/Controller/Estimator'
 * '<S5>'   : 'Controller/Controller/Attitude Controller/PID Controller'
 * '<S6>'   : 'Controller/Controller/Attitude Controller/PID Controller1'
 * '<S7>'   : 'Controller/Controller/Attitude Controller/PID Controller2'
 * '<S8>'   : 'Controller/Controller/Attitude Controller/PID Controller4'
 * '<S9>'   : 'Controller/Controller/Attitude Controller/PID Controller/Anti-windup'
 * '<S10>'  : 'Controller/Controller/Attitude Controller/PID Controller/D Gain'
 * '<S11>'  : 'Controller/Controller/Attitude Controller/PID Controller/External Derivative'
 * '<S12>'  : 'Controller/Controller/Attitude Controller/PID Controller/Filter'
 * '<S13>'  : 'Controller/Controller/Attitude Controller/PID Controller/Filter ICs'
 * '<S14>'  : 'Controller/Controller/Attitude Controller/PID Controller/I Gain'
 * '<S15>'  : 'Controller/Controller/Attitude Controller/PID Controller/Ideal P Gain'
 * '<S16>'  : 'Controller/Controller/Attitude Controller/PID Controller/Ideal P Gain Fdbk'
 * '<S17>'  : 'Controller/Controller/Attitude Controller/PID Controller/Integrator'
 * '<S18>'  : 'Controller/Controller/Attitude Controller/PID Controller/Integrator ICs'
 * '<S19>'  : 'Controller/Controller/Attitude Controller/PID Controller/N Copy'
 * '<S20>'  : 'Controller/Controller/Attitude Controller/PID Controller/N Gain'
 * '<S21>'  : 'Controller/Controller/Attitude Controller/PID Controller/P Copy'
 * '<S22>'  : 'Controller/Controller/Attitude Controller/PID Controller/Parallel P Gain'
 * '<S23>'  : 'Controller/Controller/Attitude Controller/PID Controller/Reset Signal'
 * '<S24>'  : 'Controller/Controller/Attitude Controller/PID Controller/Saturation'
 * '<S25>'  : 'Controller/Controller/Attitude Controller/PID Controller/Saturation Fdbk'
 * '<S26>'  : 'Controller/Controller/Attitude Controller/PID Controller/Sum'
 * '<S27>'  : 'Controller/Controller/Attitude Controller/PID Controller/Sum Fdbk'
 * '<S28>'  : 'Controller/Controller/Attitude Controller/PID Controller/Tracking Mode'
 * '<S29>'  : 'Controller/Controller/Attitude Controller/PID Controller/Tracking Mode Sum'
 * '<S30>'  : 'Controller/Controller/Attitude Controller/PID Controller/Tsamp - Integral'
 * '<S31>'  : 'Controller/Controller/Attitude Controller/PID Controller/Tsamp - Ngain'
 * '<S32>'  : 'Controller/Controller/Attitude Controller/PID Controller/postSat Signal'
 * '<S33>'  : 'Controller/Controller/Attitude Controller/PID Controller/preInt Signal'
 * '<S34>'  : 'Controller/Controller/Attitude Controller/PID Controller/preSat Signal'
 * '<S35>'  : 'Controller/Controller/Attitude Controller/PID Controller/Anti-windup/Disabled'
 * '<S36>'  : 'Controller/Controller/Attitude Controller/PID Controller/D Gain/Internal Parameters'
 * '<S37>'  : 'Controller/Controller/Attitude Controller/PID Controller/External Derivative/Error'
 * '<S38>'  : 'Controller/Controller/Attitude Controller/PID Controller/Filter/Disc. Forward Euler Filter'
 * '<S39>'  : 'Controller/Controller/Attitude Controller/PID Controller/Filter ICs/Internal IC - Filter'
 * '<S40>'  : 'Controller/Controller/Attitude Controller/PID Controller/I Gain/Disabled'
 * '<S41>'  : 'Controller/Controller/Attitude Controller/PID Controller/Ideal P Gain/Passthrough'
 * '<S42>'  : 'Controller/Controller/Attitude Controller/PID Controller/Ideal P Gain Fdbk/Disabled'
 * '<S43>'  : 'Controller/Controller/Attitude Controller/PID Controller/Integrator/Disabled'
 * '<S44>'  : 'Controller/Controller/Attitude Controller/PID Controller/Integrator ICs/Disabled'
 * '<S45>'  : 'Controller/Controller/Attitude Controller/PID Controller/N Copy/Disabled'
 * '<S46>'  : 'Controller/Controller/Attitude Controller/PID Controller/N Gain/Internal Parameters'
 * '<S47>'  : 'Controller/Controller/Attitude Controller/PID Controller/P Copy/Disabled'
 * '<S48>'  : 'Controller/Controller/Attitude Controller/PID Controller/Parallel P Gain/Internal Parameters'
 * '<S49>'  : 'Controller/Controller/Attitude Controller/PID Controller/Reset Signal/Disabled'
 * '<S50>'  : 'Controller/Controller/Attitude Controller/PID Controller/Saturation/Passthrough'
 * '<S51>'  : 'Controller/Controller/Attitude Controller/PID Controller/Saturation Fdbk/Disabled'
 * '<S52>'  : 'Controller/Controller/Attitude Controller/PID Controller/Sum/Sum_PD'
 * '<S53>'  : 'Controller/Controller/Attitude Controller/PID Controller/Sum Fdbk/Disabled'
 * '<S54>'  : 'Controller/Controller/Attitude Controller/PID Controller/Tracking Mode/Disabled'
 * '<S55>'  : 'Controller/Controller/Attitude Controller/PID Controller/Tracking Mode Sum/Passthrough'
 * '<S56>'  : 'Controller/Controller/Attitude Controller/PID Controller/Tsamp - Integral/TsSignalSpecification'
 * '<S57>'  : 'Controller/Controller/Attitude Controller/PID Controller/Tsamp - Ngain/Passthrough'
 * '<S58>'  : 'Controller/Controller/Attitude Controller/PID Controller/postSat Signal/Forward_Path'
 * '<S59>'  : 'Controller/Controller/Attitude Controller/PID Controller/preInt Signal/Internal PreInt'
 * '<S60>'  : 'Controller/Controller/Attitude Controller/PID Controller/preSat Signal/Forward_Path'
 * '<S61>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Anti-windup'
 * '<S62>'  : 'Controller/Controller/Attitude Controller/PID Controller1/D Gain'
 * '<S63>'  : 'Controller/Controller/Attitude Controller/PID Controller1/External Derivative'
 * '<S64>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Filter'
 * '<S65>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Filter ICs'
 * '<S66>'  : 'Controller/Controller/Attitude Controller/PID Controller1/I Gain'
 * '<S67>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Ideal P Gain'
 * '<S68>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Ideal P Gain Fdbk'
 * '<S69>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Integrator'
 * '<S70>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Integrator ICs'
 * '<S71>'  : 'Controller/Controller/Attitude Controller/PID Controller1/N Copy'
 * '<S72>'  : 'Controller/Controller/Attitude Controller/PID Controller1/N Gain'
 * '<S73>'  : 'Controller/Controller/Attitude Controller/PID Controller1/P Copy'
 * '<S74>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Parallel P Gain'
 * '<S75>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Reset Signal'
 * '<S76>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Saturation'
 * '<S77>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Saturation Fdbk'
 * '<S78>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Sum'
 * '<S79>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Sum Fdbk'
 * '<S80>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Tracking Mode'
 * '<S81>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Tracking Mode Sum'
 * '<S82>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Tsamp - Integral'
 * '<S83>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Tsamp - Ngain'
 * '<S84>'  : 'Controller/Controller/Attitude Controller/PID Controller1/postSat Signal'
 * '<S85>'  : 'Controller/Controller/Attitude Controller/PID Controller1/preInt Signal'
 * '<S86>'  : 'Controller/Controller/Attitude Controller/PID Controller1/preSat Signal'
 * '<S87>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Anti-windup/Disabled'
 * '<S88>'  : 'Controller/Controller/Attitude Controller/PID Controller1/D Gain/Internal Parameters'
 * '<S89>'  : 'Controller/Controller/Attitude Controller/PID Controller1/External Derivative/Error'
 * '<S90>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Filter/Disc. Forward Euler Filter'
 * '<S91>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Filter ICs/Internal IC - Filter'
 * '<S92>'  : 'Controller/Controller/Attitude Controller/PID Controller1/I Gain/Disabled'
 * '<S93>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Ideal P Gain/Passthrough'
 * '<S94>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Ideal P Gain Fdbk/Disabled'
 * '<S95>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Integrator/Disabled'
 * '<S96>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Integrator ICs/Disabled'
 * '<S97>'  : 'Controller/Controller/Attitude Controller/PID Controller1/N Copy/Disabled'
 * '<S98>'  : 'Controller/Controller/Attitude Controller/PID Controller1/N Gain/Internal Parameters'
 * '<S99>'  : 'Controller/Controller/Attitude Controller/PID Controller1/P Copy/Disabled'
 * '<S100>' : 'Controller/Controller/Attitude Controller/PID Controller1/Parallel P Gain/Internal Parameters'
 * '<S101>' : 'Controller/Controller/Attitude Controller/PID Controller1/Reset Signal/Disabled'
 * '<S102>' : 'Controller/Controller/Attitude Controller/PID Controller1/Saturation/Passthrough'
 * '<S103>' : 'Controller/Controller/Attitude Controller/PID Controller1/Saturation Fdbk/Disabled'
 * '<S104>' : 'Controller/Controller/Attitude Controller/PID Controller1/Sum/Sum_PD'
 * '<S105>' : 'Controller/Controller/Attitude Controller/PID Controller1/Sum Fdbk/Disabled'
 * '<S106>' : 'Controller/Controller/Attitude Controller/PID Controller1/Tracking Mode/Disabled'
 * '<S107>' : 'Controller/Controller/Attitude Controller/PID Controller1/Tracking Mode Sum/Passthrough'
 * '<S108>' : 'Controller/Controller/Attitude Controller/PID Controller1/Tsamp - Integral/TsSignalSpecification'
 * '<S109>' : 'Controller/Controller/Attitude Controller/PID Controller1/Tsamp - Ngain/Passthrough'
 * '<S110>' : 'Controller/Controller/Attitude Controller/PID Controller1/postSat Signal/Forward_Path'
 * '<S111>' : 'Controller/Controller/Attitude Controller/PID Controller1/preInt Signal/Internal PreInt'
 * '<S112>' : 'Controller/Controller/Attitude Controller/PID Controller1/preSat Signal/Forward_Path'
 * '<S113>' : 'Controller/Controller/Attitude Controller/PID Controller2/Anti-windup'
 * '<S114>' : 'Controller/Controller/Attitude Controller/PID Controller2/D Gain'
 * '<S115>' : 'Controller/Controller/Attitude Controller/PID Controller2/External Derivative'
 * '<S116>' : 'Controller/Controller/Attitude Controller/PID Controller2/Filter'
 * '<S117>' : 'Controller/Controller/Attitude Controller/PID Controller2/Filter ICs'
 * '<S118>' : 'Controller/Controller/Attitude Controller/PID Controller2/I Gain'
 * '<S119>' : 'Controller/Controller/Attitude Controller/PID Controller2/Ideal P Gain'
 * '<S120>' : 'Controller/Controller/Attitude Controller/PID Controller2/Ideal P Gain Fdbk'
 * '<S121>' : 'Controller/Controller/Attitude Controller/PID Controller2/Integrator'
 * '<S122>' : 'Controller/Controller/Attitude Controller/PID Controller2/Integrator ICs'
 * '<S123>' : 'Controller/Controller/Attitude Controller/PID Controller2/N Copy'
 * '<S124>' : 'Controller/Controller/Attitude Controller/PID Controller2/N Gain'
 * '<S125>' : 'Controller/Controller/Attitude Controller/PID Controller2/P Copy'
 * '<S126>' : 'Controller/Controller/Attitude Controller/PID Controller2/Parallel P Gain'
 * '<S127>' : 'Controller/Controller/Attitude Controller/PID Controller2/Reset Signal'
 * '<S128>' : 'Controller/Controller/Attitude Controller/PID Controller2/Saturation'
 * '<S129>' : 'Controller/Controller/Attitude Controller/PID Controller2/Saturation Fdbk'
 * '<S130>' : 'Controller/Controller/Attitude Controller/PID Controller2/Sum'
 * '<S131>' : 'Controller/Controller/Attitude Controller/PID Controller2/Sum Fdbk'
 * '<S132>' : 'Controller/Controller/Attitude Controller/PID Controller2/Tracking Mode'
 * '<S133>' : 'Controller/Controller/Attitude Controller/PID Controller2/Tracking Mode Sum'
 * '<S134>' : 'Controller/Controller/Attitude Controller/PID Controller2/Tsamp - Integral'
 * '<S135>' : 'Controller/Controller/Attitude Controller/PID Controller2/Tsamp - Ngain'
 * '<S136>' : 'Controller/Controller/Attitude Controller/PID Controller2/postSat Signal'
 * '<S137>' : 'Controller/Controller/Attitude Controller/PID Controller2/preInt Signal'
 * '<S138>' : 'Controller/Controller/Attitude Controller/PID Controller2/preSat Signal'
 * '<S139>' : 'Controller/Controller/Attitude Controller/PID Controller2/Anti-windup/Disabled'
 * '<S140>' : 'Controller/Controller/Attitude Controller/PID Controller2/D Gain/Disabled'
 * '<S141>' : 'Controller/Controller/Attitude Controller/PID Controller2/External Derivative/Disabled'
 * '<S142>' : 'Controller/Controller/Attitude Controller/PID Controller2/Filter/Disabled'
 * '<S143>' : 'Controller/Controller/Attitude Controller/PID Controller2/Filter ICs/Disabled'
 * '<S144>' : 'Controller/Controller/Attitude Controller/PID Controller2/I Gain/Disabled'
 * '<S145>' : 'Controller/Controller/Attitude Controller/PID Controller2/Ideal P Gain/Passthrough'
 * '<S146>' : 'Controller/Controller/Attitude Controller/PID Controller2/Ideal P Gain Fdbk/Disabled'
 * '<S147>' : 'Controller/Controller/Attitude Controller/PID Controller2/Integrator/Disabled'
 * '<S148>' : 'Controller/Controller/Attitude Controller/PID Controller2/Integrator ICs/Disabled'
 * '<S149>' : 'Controller/Controller/Attitude Controller/PID Controller2/N Copy/Disabled wSignal Specification'
 * '<S150>' : 'Controller/Controller/Attitude Controller/PID Controller2/N Gain/Disabled'
 * '<S151>' : 'Controller/Controller/Attitude Controller/PID Controller2/P Copy/Disabled'
 * '<S152>' : 'Controller/Controller/Attitude Controller/PID Controller2/Parallel P Gain/Internal Parameters'
 * '<S153>' : 'Controller/Controller/Attitude Controller/PID Controller2/Reset Signal/Disabled'
 * '<S154>' : 'Controller/Controller/Attitude Controller/PID Controller2/Saturation/Passthrough'
 * '<S155>' : 'Controller/Controller/Attitude Controller/PID Controller2/Saturation Fdbk/Disabled'
 * '<S156>' : 'Controller/Controller/Attitude Controller/PID Controller2/Sum/Passthrough_P'
 * '<S157>' : 'Controller/Controller/Attitude Controller/PID Controller2/Sum Fdbk/Disabled'
 * '<S158>' : 'Controller/Controller/Attitude Controller/PID Controller2/Tracking Mode/Disabled'
 * '<S159>' : 'Controller/Controller/Attitude Controller/PID Controller2/Tracking Mode Sum/Passthrough'
 * '<S160>' : 'Controller/Controller/Attitude Controller/PID Controller2/Tsamp - Integral/TsSignalSpecification'
 * '<S161>' : 'Controller/Controller/Attitude Controller/PID Controller2/Tsamp - Ngain/Passthrough'
 * '<S162>' : 'Controller/Controller/Attitude Controller/PID Controller2/postSat Signal/Forward_Path'
 * '<S163>' : 'Controller/Controller/Attitude Controller/PID Controller2/preInt Signal/Internal PreInt'
 * '<S164>' : 'Controller/Controller/Attitude Controller/PID Controller2/preSat Signal/Forward_Path'
 * '<S165>' : 'Controller/Controller/Attitude Controller/PID Controller4/Anti-windup'
 * '<S166>' : 'Controller/Controller/Attitude Controller/PID Controller4/D Gain'
 * '<S167>' : 'Controller/Controller/Attitude Controller/PID Controller4/External Derivative'
 * '<S168>' : 'Controller/Controller/Attitude Controller/PID Controller4/Filter'
 * '<S169>' : 'Controller/Controller/Attitude Controller/PID Controller4/Filter ICs'
 * '<S170>' : 'Controller/Controller/Attitude Controller/PID Controller4/I Gain'
 * '<S171>' : 'Controller/Controller/Attitude Controller/PID Controller4/Ideal P Gain'
 * '<S172>' : 'Controller/Controller/Attitude Controller/PID Controller4/Ideal P Gain Fdbk'
 * '<S173>' : 'Controller/Controller/Attitude Controller/PID Controller4/Integrator'
 * '<S174>' : 'Controller/Controller/Attitude Controller/PID Controller4/Integrator ICs'
 * '<S175>' : 'Controller/Controller/Attitude Controller/PID Controller4/N Copy'
 * '<S176>' : 'Controller/Controller/Attitude Controller/PID Controller4/N Gain'
 * '<S177>' : 'Controller/Controller/Attitude Controller/PID Controller4/P Copy'
 * '<S178>' : 'Controller/Controller/Attitude Controller/PID Controller4/Parallel P Gain'
 * '<S179>' : 'Controller/Controller/Attitude Controller/PID Controller4/Reset Signal'
 * '<S180>' : 'Controller/Controller/Attitude Controller/PID Controller4/Saturation'
 * '<S181>' : 'Controller/Controller/Attitude Controller/PID Controller4/Saturation Fdbk'
 * '<S182>' : 'Controller/Controller/Attitude Controller/PID Controller4/Sum'
 * '<S183>' : 'Controller/Controller/Attitude Controller/PID Controller4/Sum Fdbk'
 * '<S184>' : 'Controller/Controller/Attitude Controller/PID Controller4/Tracking Mode'
 * '<S185>' : 'Controller/Controller/Attitude Controller/PID Controller4/Tracking Mode Sum'
 * '<S186>' : 'Controller/Controller/Attitude Controller/PID Controller4/Tsamp - Integral'
 * '<S187>' : 'Controller/Controller/Attitude Controller/PID Controller4/Tsamp - Ngain'
 * '<S188>' : 'Controller/Controller/Attitude Controller/PID Controller4/postSat Signal'
 * '<S189>' : 'Controller/Controller/Attitude Controller/PID Controller4/preInt Signal'
 * '<S190>' : 'Controller/Controller/Attitude Controller/PID Controller4/preSat Signal'
 * '<S191>' : 'Controller/Controller/Attitude Controller/PID Controller4/Anti-windup/Disabled'
 * '<S192>' : 'Controller/Controller/Attitude Controller/PID Controller4/D Gain/Disabled'
 * '<S193>' : 'Controller/Controller/Attitude Controller/PID Controller4/External Derivative/Disabled'
 * '<S194>' : 'Controller/Controller/Attitude Controller/PID Controller4/Filter/Disabled'
 * '<S195>' : 'Controller/Controller/Attitude Controller/PID Controller4/Filter ICs/Disabled'
 * '<S196>' : 'Controller/Controller/Attitude Controller/PID Controller4/I Gain/Disabled'
 * '<S197>' : 'Controller/Controller/Attitude Controller/PID Controller4/Ideal P Gain/Passthrough'
 * '<S198>' : 'Controller/Controller/Attitude Controller/PID Controller4/Ideal P Gain Fdbk/Disabled'
 * '<S199>' : 'Controller/Controller/Attitude Controller/PID Controller4/Integrator/Disabled'
 * '<S200>' : 'Controller/Controller/Attitude Controller/PID Controller4/Integrator ICs/Disabled'
 * '<S201>' : 'Controller/Controller/Attitude Controller/PID Controller4/N Copy/Disabled wSignal Specification'
 * '<S202>' : 'Controller/Controller/Attitude Controller/PID Controller4/N Gain/Disabled'
 * '<S203>' : 'Controller/Controller/Attitude Controller/PID Controller4/P Copy/Disabled'
 * '<S204>' : 'Controller/Controller/Attitude Controller/PID Controller4/Parallel P Gain/Internal Parameters'
 * '<S205>' : 'Controller/Controller/Attitude Controller/PID Controller4/Reset Signal/Disabled'
 * '<S206>' : 'Controller/Controller/Attitude Controller/PID Controller4/Saturation/Passthrough'
 * '<S207>' : 'Controller/Controller/Attitude Controller/PID Controller4/Saturation Fdbk/Disabled'
 * '<S208>' : 'Controller/Controller/Attitude Controller/PID Controller4/Sum/Passthrough_P'
 * '<S209>' : 'Controller/Controller/Attitude Controller/PID Controller4/Sum Fdbk/Disabled'
 * '<S210>' : 'Controller/Controller/Attitude Controller/PID Controller4/Tracking Mode/Disabled'
 * '<S211>' : 'Controller/Controller/Attitude Controller/PID Controller4/Tracking Mode Sum/Passthrough'
 * '<S212>' : 'Controller/Controller/Attitude Controller/PID Controller4/Tsamp - Integral/TsSignalSpecification'
 * '<S213>' : 'Controller/Controller/Attitude Controller/PID Controller4/Tsamp - Ngain/Passthrough'
 * '<S214>' : 'Controller/Controller/Attitude Controller/PID Controller4/postSat Signal/Forward_Path'
 * '<S215>' : 'Controller/Controller/Attitude Controller/PID Controller4/preInt Signal/Internal PreInt'
 * '<S216>' : 'Controller/Controller/Attitude Controller/PID Controller4/preSat Signal/Forward_Path'
 * '<S217>' : 'Controller/Controller/Estimator/AHRS_Complementary_Filter'
 * '<S218>' : 'Controller/Controller/Estimator/Altitude world accel rotation'
 * '<S219>' : 'Controller/Controller/Estimator/Kalman Filter'
 */
#endif                                 /* Controller_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */

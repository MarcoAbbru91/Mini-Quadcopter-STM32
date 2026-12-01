/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: Controller.h
 *
 * Code generated for Simulink model 'Controller'.
 *
 * Model version                  : 2.164
 * Simulink Coder version         : 26.1 (R2026a) 20-Nov-2025
 * C/C++ source code generated on : Tue May 19 21:07:07 2026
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
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#include "math.h"
#endif                                 /* Controller_COMMON_INCLUDES_ */

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

/* Forward declaration for rtModel */
typedef struct tag_RTM RT_MODEL;

/* Block signals and states (default storage) for system '<Root>' */
typedef struct {
  real_T Filter_DSTATE;                /* '<S88>/Filter' */
  real_T Filter_DSTATE_f;              /* '<S36>/Filter' */
  real_T Filter_DSTATE_a;              /* '<S140>/Filter' */
} DW;

/* External inputs (root inport signals with default storage) */
typedef struct {
  real_T des_Altitude;                 /* '<Root>/des_Altitude' */
  real_T des_Roll;                     /* '<Root>/des_Roll' */
  real_T des_Pitch;                    /* '<Root>/des_Pitch' */
  real_T des_Yaw;                      /* '<Root>/des_Yaw' */
  real_T meas_Vel_Z;                   /* '<Root>/meas_Vel_Z' */
  real_T meas_Pos_Z;                   /* '<Root>/meas_Pos_Z' */
  real_T meas_Roll;                    /* '<Root>/meas_Roll' */
  real_T meas_Pitch;                   /* '<Root>/meas_Pitch' */
  real_T meas_Yaw;                     /* '<Root>/meas_Yaw' */
} ExtU;

/* External outputs (root outports fed by signals with default storage) */
typedef struct {
  real_T Thrust;                       /* '<Root>/Thrust' */
  real_T Roll;                         /* '<Root>/Roll' */
  real_T Pitch;                        /* '<Root>/Pitch' */
  real_T Yaw;                          /* '<Root>/Yaw' */
} ExtY;

/* Real-time Model Data Structure */
struct tag_RTM {
  const char_T * volatile errorStatus;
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
 * The generated code includes comments that allow you to trace directly
 * back to the appropriate location in the model.  The basic format
 * is <system>/block_name, where system is the system number (uniquely
 * assigned by Simulink) and block_name is the name of the block.
 *
 * Note that this particular code originates from a subsystem build,
 * and has its own system numbers different from the parent model.
 * Refer to the system hierarchy for this subsystem below, and use the
 * MATLAB hilite_system command to trace the generated code back
 * to the parent model.  For example,
 *
 * hilite_system('Controller/Controller')    - opens subsystem Controller/Controller
 * hilite_system('Controller/Controller/Kp') - opens and selects block Kp
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'Controller'
 * '<S1>'   : 'Controller/Controller'
 * '<S2>'   : 'Controller/Controller/Altitude Controller'
 * '<S3>'   : 'Controller/Controller/Attitude Controller'
 * '<S4>'   : 'Controller/Controller/Attitude Controller/PID Controller'
 * '<S5>'   : 'Controller/Controller/Attitude Controller/PID Controller1'
 * '<S6>'   : 'Controller/Controller/Attitude Controller/PID Controller2'
 * '<S7>'   : 'Controller/Controller/Attitude Controller/PID Controller/Anti-windup'
 * '<S8>'   : 'Controller/Controller/Attitude Controller/PID Controller/D Gain'
 * '<S9>'   : 'Controller/Controller/Attitude Controller/PID Controller/External Derivative'
 * '<S10>'  : 'Controller/Controller/Attitude Controller/PID Controller/Filter'
 * '<S11>'  : 'Controller/Controller/Attitude Controller/PID Controller/Filter ICs'
 * '<S12>'  : 'Controller/Controller/Attitude Controller/PID Controller/I Gain'
 * '<S13>'  : 'Controller/Controller/Attitude Controller/PID Controller/Ideal P Gain'
 * '<S14>'  : 'Controller/Controller/Attitude Controller/PID Controller/Ideal P Gain Fdbk'
 * '<S15>'  : 'Controller/Controller/Attitude Controller/PID Controller/Integrator'
 * '<S16>'  : 'Controller/Controller/Attitude Controller/PID Controller/Integrator ICs'
 * '<S17>'  : 'Controller/Controller/Attitude Controller/PID Controller/N Copy'
 * '<S18>'  : 'Controller/Controller/Attitude Controller/PID Controller/N Gain'
 * '<S19>'  : 'Controller/Controller/Attitude Controller/PID Controller/P Copy'
 * '<S20>'  : 'Controller/Controller/Attitude Controller/PID Controller/Parallel P Gain'
 * '<S21>'  : 'Controller/Controller/Attitude Controller/PID Controller/Reset Signal'
 * '<S22>'  : 'Controller/Controller/Attitude Controller/PID Controller/Saturation'
 * '<S23>'  : 'Controller/Controller/Attitude Controller/PID Controller/Saturation Fdbk'
 * '<S24>'  : 'Controller/Controller/Attitude Controller/PID Controller/Sum'
 * '<S25>'  : 'Controller/Controller/Attitude Controller/PID Controller/Sum Fdbk'
 * '<S26>'  : 'Controller/Controller/Attitude Controller/PID Controller/Tracking Mode'
 * '<S27>'  : 'Controller/Controller/Attitude Controller/PID Controller/Tracking Mode Sum'
 * '<S28>'  : 'Controller/Controller/Attitude Controller/PID Controller/Tsamp - Integral'
 * '<S29>'  : 'Controller/Controller/Attitude Controller/PID Controller/Tsamp - Ngain'
 * '<S30>'  : 'Controller/Controller/Attitude Controller/PID Controller/postSat Signal'
 * '<S31>'  : 'Controller/Controller/Attitude Controller/PID Controller/preInt Signal'
 * '<S32>'  : 'Controller/Controller/Attitude Controller/PID Controller/preSat Signal'
 * '<S33>'  : 'Controller/Controller/Attitude Controller/PID Controller/Anti-windup/Disabled'
 * '<S34>'  : 'Controller/Controller/Attitude Controller/PID Controller/D Gain/Internal Parameters'
 * '<S35>'  : 'Controller/Controller/Attitude Controller/PID Controller/External Derivative/Error'
 * '<S36>'  : 'Controller/Controller/Attitude Controller/PID Controller/Filter/Disc. Forward Euler Filter'
 * '<S37>'  : 'Controller/Controller/Attitude Controller/PID Controller/Filter ICs/Internal IC - Filter'
 * '<S38>'  : 'Controller/Controller/Attitude Controller/PID Controller/I Gain/Disabled'
 * '<S39>'  : 'Controller/Controller/Attitude Controller/PID Controller/Ideal P Gain/Passthrough'
 * '<S40>'  : 'Controller/Controller/Attitude Controller/PID Controller/Ideal P Gain Fdbk/Disabled'
 * '<S41>'  : 'Controller/Controller/Attitude Controller/PID Controller/Integrator/Disabled'
 * '<S42>'  : 'Controller/Controller/Attitude Controller/PID Controller/Integrator ICs/Disabled'
 * '<S43>'  : 'Controller/Controller/Attitude Controller/PID Controller/N Copy/Disabled'
 * '<S44>'  : 'Controller/Controller/Attitude Controller/PID Controller/N Gain/Internal Parameters'
 * '<S45>'  : 'Controller/Controller/Attitude Controller/PID Controller/P Copy/Disabled'
 * '<S46>'  : 'Controller/Controller/Attitude Controller/PID Controller/Parallel P Gain/Internal Parameters'
 * '<S47>'  : 'Controller/Controller/Attitude Controller/PID Controller/Reset Signal/Disabled'
 * '<S48>'  : 'Controller/Controller/Attitude Controller/PID Controller/Saturation/Passthrough'
 * '<S49>'  : 'Controller/Controller/Attitude Controller/PID Controller/Saturation Fdbk/Disabled'
 * '<S50>'  : 'Controller/Controller/Attitude Controller/PID Controller/Sum/Sum_PD'
 * '<S51>'  : 'Controller/Controller/Attitude Controller/PID Controller/Sum Fdbk/Disabled'
 * '<S52>'  : 'Controller/Controller/Attitude Controller/PID Controller/Tracking Mode/Disabled'
 * '<S53>'  : 'Controller/Controller/Attitude Controller/PID Controller/Tracking Mode Sum/Passthrough'
 * '<S54>'  : 'Controller/Controller/Attitude Controller/PID Controller/Tsamp - Integral/TsSignalSpecification'
 * '<S55>'  : 'Controller/Controller/Attitude Controller/PID Controller/Tsamp - Ngain/Passthrough'
 * '<S56>'  : 'Controller/Controller/Attitude Controller/PID Controller/postSat Signal/Forward_Path'
 * '<S57>'  : 'Controller/Controller/Attitude Controller/PID Controller/preInt Signal/Internal PreInt'
 * '<S58>'  : 'Controller/Controller/Attitude Controller/PID Controller/preSat Signal/Forward_Path'
 * '<S59>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Anti-windup'
 * '<S60>'  : 'Controller/Controller/Attitude Controller/PID Controller1/D Gain'
 * '<S61>'  : 'Controller/Controller/Attitude Controller/PID Controller1/External Derivative'
 * '<S62>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Filter'
 * '<S63>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Filter ICs'
 * '<S64>'  : 'Controller/Controller/Attitude Controller/PID Controller1/I Gain'
 * '<S65>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Ideal P Gain'
 * '<S66>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Ideal P Gain Fdbk'
 * '<S67>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Integrator'
 * '<S68>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Integrator ICs'
 * '<S69>'  : 'Controller/Controller/Attitude Controller/PID Controller1/N Copy'
 * '<S70>'  : 'Controller/Controller/Attitude Controller/PID Controller1/N Gain'
 * '<S71>'  : 'Controller/Controller/Attitude Controller/PID Controller1/P Copy'
 * '<S72>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Parallel P Gain'
 * '<S73>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Reset Signal'
 * '<S74>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Saturation'
 * '<S75>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Saturation Fdbk'
 * '<S76>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Sum'
 * '<S77>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Sum Fdbk'
 * '<S78>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Tracking Mode'
 * '<S79>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Tracking Mode Sum'
 * '<S80>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Tsamp - Integral'
 * '<S81>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Tsamp - Ngain'
 * '<S82>'  : 'Controller/Controller/Attitude Controller/PID Controller1/postSat Signal'
 * '<S83>'  : 'Controller/Controller/Attitude Controller/PID Controller1/preInt Signal'
 * '<S84>'  : 'Controller/Controller/Attitude Controller/PID Controller1/preSat Signal'
 * '<S85>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Anti-windup/Disabled'
 * '<S86>'  : 'Controller/Controller/Attitude Controller/PID Controller1/D Gain/Internal Parameters'
 * '<S87>'  : 'Controller/Controller/Attitude Controller/PID Controller1/External Derivative/Error'
 * '<S88>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Filter/Disc. Forward Euler Filter'
 * '<S89>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Filter ICs/Internal IC - Filter'
 * '<S90>'  : 'Controller/Controller/Attitude Controller/PID Controller1/I Gain/Disabled'
 * '<S91>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Ideal P Gain/Passthrough'
 * '<S92>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Ideal P Gain Fdbk/Disabled'
 * '<S93>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Integrator/Disabled'
 * '<S94>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Integrator ICs/Disabled'
 * '<S95>'  : 'Controller/Controller/Attitude Controller/PID Controller1/N Copy/Disabled'
 * '<S96>'  : 'Controller/Controller/Attitude Controller/PID Controller1/N Gain/Internal Parameters'
 * '<S97>'  : 'Controller/Controller/Attitude Controller/PID Controller1/P Copy/Disabled'
 * '<S98>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Parallel P Gain/Internal Parameters'
 * '<S99>'  : 'Controller/Controller/Attitude Controller/PID Controller1/Reset Signal/Disabled'
 * '<S100>' : 'Controller/Controller/Attitude Controller/PID Controller1/Saturation/Passthrough'
 * '<S101>' : 'Controller/Controller/Attitude Controller/PID Controller1/Saturation Fdbk/Disabled'
 * '<S102>' : 'Controller/Controller/Attitude Controller/PID Controller1/Sum/Sum_PD'
 * '<S103>' : 'Controller/Controller/Attitude Controller/PID Controller1/Sum Fdbk/Disabled'
 * '<S104>' : 'Controller/Controller/Attitude Controller/PID Controller1/Tracking Mode/Disabled'
 * '<S105>' : 'Controller/Controller/Attitude Controller/PID Controller1/Tracking Mode Sum/Passthrough'
 * '<S106>' : 'Controller/Controller/Attitude Controller/PID Controller1/Tsamp - Integral/TsSignalSpecification'
 * '<S107>' : 'Controller/Controller/Attitude Controller/PID Controller1/Tsamp - Ngain/Passthrough'
 * '<S108>' : 'Controller/Controller/Attitude Controller/PID Controller1/postSat Signal/Forward_Path'
 * '<S109>' : 'Controller/Controller/Attitude Controller/PID Controller1/preInt Signal/Internal PreInt'
 * '<S110>' : 'Controller/Controller/Attitude Controller/PID Controller1/preSat Signal/Forward_Path'
 * '<S111>' : 'Controller/Controller/Attitude Controller/PID Controller2/Anti-windup'
 * '<S112>' : 'Controller/Controller/Attitude Controller/PID Controller2/D Gain'
 * '<S113>' : 'Controller/Controller/Attitude Controller/PID Controller2/External Derivative'
 * '<S114>' : 'Controller/Controller/Attitude Controller/PID Controller2/Filter'
 * '<S115>' : 'Controller/Controller/Attitude Controller/PID Controller2/Filter ICs'
 * '<S116>' : 'Controller/Controller/Attitude Controller/PID Controller2/I Gain'
 * '<S117>' : 'Controller/Controller/Attitude Controller/PID Controller2/Ideal P Gain'
 * '<S118>' : 'Controller/Controller/Attitude Controller/PID Controller2/Ideal P Gain Fdbk'
 * '<S119>' : 'Controller/Controller/Attitude Controller/PID Controller2/Integrator'
 * '<S120>' : 'Controller/Controller/Attitude Controller/PID Controller2/Integrator ICs'
 * '<S121>' : 'Controller/Controller/Attitude Controller/PID Controller2/N Copy'
 * '<S122>' : 'Controller/Controller/Attitude Controller/PID Controller2/N Gain'
 * '<S123>' : 'Controller/Controller/Attitude Controller/PID Controller2/P Copy'
 * '<S124>' : 'Controller/Controller/Attitude Controller/PID Controller2/Parallel P Gain'
 * '<S125>' : 'Controller/Controller/Attitude Controller/PID Controller2/Reset Signal'
 * '<S126>' : 'Controller/Controller/Attitude Controller/PID Controller2/Saturation'
 * '<S127>' : 'Controller/Controller/Attitude Controller/PID Controller2/Saturation Fdbk'
 * '<S128>' : 'Controller/Controller/Attitude Controller/PID Controller2/Sum'
 * '<S129>' : 'Controller/Controller/Attitude Controller/PID Controller2/Sum Fdbk'
 * '<S130>' : 'Controller/Controller/Attitude Controller/PID Controller2/Tracking Mode'
 * '<S131>' : 'Controller/Controller/Attitude Controller/PID Controller2/Tracking Mode Sum'
 * '<S132>' : 'Controller/Controller/Attitude Controller/PID Controller2/Tsamp - Integral'
 * '<S133>' : 'Controller/Controller/Attitude Controller/PID Controller2/Tsamp - Ngain'
 * '<S134>' : 'Controller/Controller/Attitude Controller/PID Controller2/postSat Signal'
 * '<S135>' : 'Controller/Controller/Attitude Controller/PID Controller2/preInt Signal'
 * '<S136>' : 'Controller/Controller/Attitude Controller/PID Controller2/preSat Signal'
 * '<S137>' : 'Controller/Controller/Attitude Controller/PID Controller2/Anti-windup/Disabled'
 * '<S138>' : 'Controller/Controller/Attitude Controller/PID Controller2/D Gain/Internal Parameters'
 * '<S139>' : 'Controller/Controller/Attitude Controller/PID Controller2/External Derivative/Error'
 * '<S140>' : 'Controller/Controller/Attitude Controller/PID Controller2/Filter/Disc. Forward Euler Filter'
 * '<S141>' : 'Controller/Controller/Attitude Controller/PID Controller2/Filter ICs/Internal IC - Filter'
 * '<S142>' : 'Controller/Controller/Attitude Controller/PID Controller2/I Gain/Disabled'
 * '<S143>' : 'Controller/Controller/Attitude Controller/PID Controller2/Ideal P Gain/Passthrough'
 * '<S144>' : 'Controller/Controller/Attitude Controller/PID Controller2/Ideal P Gain Fdbk/Disabled'
 * '<S145>' : 'Controller/Controller/Attitude Controller/PID Controller2/Integrator/Disabled'
 * '<S146>' : 'Controller/Controller/Attitude Controller/PID Controller2/Integrator ICs/Disabled'
 * '<S147>' : 'Controller/Controller/Attitude Controller/PID Controller2/N Copy/Disabled'
 * '<S148>' : 'Controller/Controller/Attitude Controller/PID Controller2/N Gain/Internal Parameters'
 * '<S149>' : 'Controller/Controller/Attitude Controller/PID Controller2/P Copy/Disabled'
 * '<S150>' : 'Controller/Controller/Attitude Controller/PID Controller2/Parallel P Gain/Internal Parameters'
 * '<S151>' : 'Controller/Controller/Attitude Controller/PID Controller2/Reset Signal/Disabled'
 * '<S152>' : 'Controller/Controller/Attitude Controller/PID Controller2/Saturation/Passthrough'
 * '<S153>' : 'Controller/Controller/Attitude Controller/PID Controller2/Saturation Fdbk/Disabled'
 * '<S154>' : 'Controller/Controller/Attitude Controller/PID Controller2/Sum/Sum_PD'
 * '<S155>' : 'Controller/Controller/Attitude Controller/PID Controller2/Sum Fdbk/Disabled'
 * '<S156>' : 'Controller/Controller/Attitude Controller/PID Controller2/Tracking Mode/Disabled'
 * '<S157>' : 'Controller/Controller/Attitude Controller/PID Controller2/Tracking Mode Sum/Passthrough'
 * '<S158>' : 'Controller/Controller/Attitude Controller/PID Controller2/Tsamp - Integral/TsSignalSpecification'
 * '<S159>' : 'Controller/Controller/Attitude Controller/PID Controller2/Tsamp - Ngain/Passthrough'
 * '<S160>' : 'Controller/Controller/Attitude Controller/PID Controller2/postSat Signal/Forward_Path'
 * '<S161>' : 'Controller/Controller/Attitude Controller/PID Controller2/preInt Signal/Internal PreInt'
 * '<S162>' : 'Controller/Controller/Attitude Controller/PID Controller2/preSat Signal/Forward_Path'
 */
#endif                                 /* Controller_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */

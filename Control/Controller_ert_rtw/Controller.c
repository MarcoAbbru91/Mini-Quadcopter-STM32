/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: Controller.c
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

#include "Controller.h"
#include "rtwtypes.h"

/* Block signals and states (default storage) */
DW rtDW;

/* External inputs (root inport signals with default storage) */
ExtU rtU;

/* External outputs (root outports fed by signals with default storage) */
ExtY rtY;

/* Real-time model */
static RT_MODEL rtM_;
RT_MODEL *const rtM = &rtM_;

/* Model step function */
void Controller_step(void)
{
  real_T rtb_Err_Yaw;
  real_T rtb_Err_Yaw_l;
  real_T rtb_Err_Yaw_o;
  real_T rtb_FilterCoefficient;
  real_T rtb_FilterCoefficient_a;
  real_T rtb_FilterCoefficient_e;

  /* Outputs for Atomic SubSystem: '<Root>/Controller' */
  /* Sum: '<S1>/Sum1' incorporates:
   *  Inport: '<Root>/des_Roll'
   *  Inport: '<Root>/meas_Roll'
   */
  rtb_Err_Yaw = rtU.des_Roll - rtU.meas_Roll;

  /* Gain: '<S96>/Filter Coefficient' incorporates:
   *  DiscreteIntegrator: '<S88>/Filter'
   *  Gain: '<S86>/Derivative Gain'
   *  Sum: '<S88>/SumD'
   */
  rtb_FilterCoefficient = (15.0 * rtb_Err_Yaw - rtDW.Filter_DSTATE) * 100.0;

  /* Sum: '<S1>/Sum2' incorporates:
   *  Inport: '<Root>/des_Pitch'
   *  Inport: '<Root>/meas_Pitch'
   */
  rtb_Err_Yaw_l = rtU.des_Pitch - rtU.meas_Pitch;

  /* Gain: '<S44>/Filter Coefficient' incorporates:
   *  DiscreteIntegrator: '<S36>/Filter'
   *  Gain: '<S34>/Derivative Gain'
   *  Sum: '<S36>/SumD'
   */
  rtb_FilterCoefficient_e = (15.0 * rtb_Err_Yaw_l - rtDW.Filter_DSTATE_f) *
    100.0;

  /* Sum: '<S1>/Sum3' incorporates:
   *  Inport: '<Root>/des_Yaw'
   *  Inport: '<Root>/meas_Yaw'
   */
  rtb_Err_Yaw_o = rtU.des_Yaw - rtU.meas_Yaw;

  /* Gain: '<S148>/Filter Coefficient' incorporates:
   *  DiscreteIntegrator: '<S140>/Filter'
   *  Gain: '<S138>/Derivative Gain'
   *  Sum: '<S140>/SumD'
   */
  rtb_FilterCoefficient_a = (190.0 * rtb_Err_Yaw_o - rtDW.Filter_DSTATE_a) *
    100.0;

  /* Update for DiscreteIntegrator: '<S88>/Filter' */
  rtDW.Filter_DSTATE += 0.002 * rtb_FilterCoefficient;

  /* Update for DiscreteIntegrator: '<S36>/Filter' */
  rtDW.Filter_DSTATE_f += 0.002 * rtb_FilterCoefficient_e;

  /* Update for DiscreteIntegrator: '<S140>/Filter' */
  rtDW.Filter_DSTATE_a += 0.002 * rtb_FilterCoefficient_a;

  /* Outport: '<Root>/Thrust' incorporates:
   *  Constant: '<S2>/Derivative'
   *  Constant: '<S2>/Proportional'
   *  Inport: '<Root>/des_Altitude'
   *  Inport: '<Root>/meas_Pos_Z'
   *  Inport: '<Root>/meas_Vel_Z'
   *  Product: '<S2>/Product'
   *  Product: '<S2>/Product1'
   *  Sum: '<S1>/Sum'
   *  Sum: '<S2>/Sum'
   */
  rtY.Thrust = (rtU.des_Altitude - rtU.meas_Pos_Z) * 2500.0 - rtU.meas_Vel_Z *
    500.0;

  /* Outport: '<Root>/Roll' incorporates:
   *  Gain: '<S98>/Proportional Gain'
   *  Sum: '<S102>/Sum'
   */
  rtY.Roll = 50.0 * rtb_Err_Yaw + rtb_FilterCoefficient;

  /* Outport: '<Root>/Pitch' incorporates:
   *  Gain: '<S46>/Proportional Gain'
   *  Sum: '<S50>/Sum'
   */
  rtY.Pitch = 50.0 * rtb_Err_Yaw_l + rtb_FilterCoefficient_e;

  /* Outport: '<Root>/Yaw' incorporates:
   *  Gain: '<S150>/Proportional Gain'
   *  Sum: '<S154>/Sum'
   */
  rtY.Yaw = 400.0 * rtb_Err_Yaw_o + rtb_FilterCoefficient_a;

  /* End of Outputs for SubSystem: '<Root>/Controller' */
}

/* Model initialize function */
void Controller_initialize(void)
{
  /* (no initialization code required) */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */

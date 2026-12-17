/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: Controller.c
 *
 * Code generated for Simulink model 'Controller'.
 *
 * Model version                  : 2.489
 * Simulink Coder version         : 26.1 (R2026a) 20-Nov-2025
 * C/C++ source code generated on : Thu Dec 17 10:36:00 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex-M
 * Code generation objectives:
 *    1. Execution efficiency
 *    2. RAM efficiency
 * Validation result: Not run
 */

#include "Controller.h"
#include <math.h>
#include <stdint.h>
#include <stdbool.h>
#include "math.h"

/* Block signals and states (default storage) */
DW rtDW;

/* External inputs (root inport signals with default storage) */
ExtU rtU;

/* External outputs (root outports fed by signals with default storage) */
ExtY rtY;

/* Real-time model */
static RT_MODEL rtM_;
RT_MODEL *const rtM = &rtM_;
extern float rt_atan2f_snf(float u0, float u1);
static double rtGetNaN(void);
static float rtGetNaNF(void);

/*===========*
 * Constants *
 *===========*/
#define RT_PI                          3.14159265358979323846
#define RT_PIF                         3.1415927F
#define RT_LN_10                       2.30258509299404568402
#define RT_LN_10F                      2.3025851F
#define RT_LOG10E                      0.43429448190325182765
#define RT_LOG10EF                     0.43429449F
#define RT_E                           2.7182818284590452354
#define RT_EF                          2.7182817F

/*
 * UNUSED_PARAMETER(x)
 *   Used to specify that a function parameter (argument) is required but not
 *   accessed by the function body.
 */
#ifndef UNUSED_PARAMETER
#if defined(__LCC__)
#define UNUSED_PARAMETER(x)                                      /* do nothing */
#else

/*
 * This is the semi-ANSI standard way of indicating that an
 * unused function parameter is required.
 */
#define UNUSED_PARAMETER(x)            (void) (x)
#endif
#endif

extern double rtInf;
extern double rtMinusInf;
extern double rtNaN;
extern float rtInfF;
extern float rtMinusInfF;
extern float rtNaNF;
static bool rtIsInf(double value);
static bool rtIsInfF(float value);
static bool rtIsNaN(double value);
static bool rtIsNaNF(float value);
double rtNaN = -(double)NAN;
double rtInf = (double)INFINITY;
double rtMinusInf = -(double)INFINITY;
float rtNaNF = -(float)NAN;
float rtInfF = (float)INFINITY;
float rtMinusInfF = -(float)INFINITY;

/* Return rtNaN needed by the generated code. */
static double rtGetNaN(void)
{
  return rtNaN;
}

/* Return rtNaNF needed by the generated code. */
static float rtGetNaNF(void)
{
  return rtNaNF;
}

/* Test if value is infinite */
static bool rtIsInf(double value)
{
  return (bool)isinf(value);
}

/* Test if single-precision value is infinite */
static bool rtIsInfF(float value)
{
  return (bool)isinf(value);
}

/* Test if value is not a number */
static bool rtIsNaN(double value)
{
  return (bool)(isnan(value) != 0);
}

/* Test if single-precision value is not a number */
static bool rtIsNaNF(float value)
{
  return (bool)(isnan(value) != 0);
}

float rt_atan2f_snf(float u0, float u1)
{
  float y;
  if (rtIsNaNF(u0) || rtIsNaNF(u1)) {
    y = (rtNaNF);
  } else if (rtIsInfF(u0) && rtIsInfF(u1)) {
    int32_t tmp;
    int32_t tmp_0;
    if (u0 > 0.0F) {
      tmp = 1;
    } else {
      tmp = -1;
    }

    if (u1 > 0.0F) {
      tmp_0 = 1;
    } else {
      tmp_0 = -1;
    }

    y = atan2f((float)tmp, (float)tmp_0);
  } else if (u1 == 0.0F) {
    if (u0 > 0.0F) {
      y = RT_PIF / 2.0F;
    } else if (u0 < 0.0F) {
      y = -(RT_PIF / 2.0F);
    } else {
      y = 0.0F;
    }
  } else {
    y = atan2f(u0, u1);
  }

  return y;
}

/* Model step function */
void Controller_step(void)
{
  float cphi;
  float cphi_tmp;
  float cphi_tmp_0;
  float roll_acc_est_tmp;
  float rtb_Err_Pitch;
  float rtb_Product1;
  float sphi;
  float sth;
  int32_t A_tmp;
  int32_t A_tmp_0;
  int32_t i;
  int32_t y_tmp_1;
  int8_t y_tmp[3];
  int8_t y_tmp_0[3];

  /* Outputs for Atomic SubSystem: '<Root>/Controller' */
  /* Product: '<S2>/Product1' incorporates:
   *  Constant: '<S2>/Derivative'
   *  DiscreteTransferFcn: '<S1>/Discrete Transfer Fcn'
   */
  rtb_Product1 = 0.012578449F * rtDW.DiscreteTransferFcn_states * 105.0F;

  /* MATLAB Function: '<S4>/AHRS_Complementary_Filter' incorporates:
   *  Constant: '<S4>/Constant1'
   *  Constant: '<S4>/Constant4'
   *  Inport: '<Root>/meas_Pitch_rate'
   *  Inport: '<Root>/meas_Roll_rate'
   *  Inport: '<Root>/meas_X_accel'
   *  Inport: '<Root>/meas_X_magneto'
   *  Inport: '<Root>/meas_Y_accel'
   *  Inport: '<Root>/meas_Y_magneto'
   *  Inport: '<Root>/meas_Yaw_rate'
   *  Inport: '<Root>/meas_Z_accel'
   *  Inport: '<Root>/meas_Z_magneto'
   *  Trigonometry: '<S218>/Cos'
   *  Trigonometry: '<S218>/Cos1'
   */
  rtDW.roll_acc_est = rt_atan2f_snf(rtU.meas_accel_Y, rtU.meas_accel_Z);
  rtDW.pitch_acc_est = rt_atan2f_snf(-rtU.meas_accel_X, sqrtf(rtU.meas_accel_Y *
    rtU.meas_accel_Y + rtU.meas_accel_Z * rtU.meas_accel_Z));
  if (!rtDW.init_done_not_empty) {
    rtDW.roll_prev = rtDW.roll_acc_est;
    rtDW.pitch_prev = rtDW.pitch_acc_est;
    rtDW.init_done_not_empty = true;
  }

  rtb_Err_Pitch = sinf(rtDW.roll_prev);
  rtDW.cphi_p = cosf(rtDW.roll_prev);
  roll_acc_est_tmp = rtU.meas_Pitch * rtb_Err_Pitch + rtU.meas_Yawl *
    rtDW.cphi_p;
  rtDW.roll_acc_est = ((roll_acc_est_tmp * tanf(rtDW.pitch_prev) + rtU.meas_Roll)
                       * 0.002F + rtDW.roll_prev) * 0.96F + 0.04000002F *
    rtDW.roll_acc_est;
  rtDW.pitch_acc_est = ((rtU.meas_Pitch * rtDW.cphi_p - rtU.meas_Yawl *
    rtb_Err_Pitch) * 0.002F + rtDW.pitch_prev) * 0.96F + 0.04000002F *
    rtDW.pitch_acc_est;
  cphi_tmp_0 = cosf(rtDW.roll_acc_est);
  sphi = sinf(rtDW.roll_acc_est);
  sth = sinf(rtDW.pitch_acc_est);
  cphi_tmp = cosf(rtDW.pitch_acc_est);
  cphi = rt_atan2f_snf(-(rtU.meas_Y_magneto * cphi_tmp_0 - rtU.meas_Z_magneto *
    sphi), (rtU.meas_Y_magneto * sphi * sth + rtU.meas_X_magneto * cphi_tmp) +
                       rtU.meas_Z_magneto * cphi_tmp_0 * sth);
  if (!rtDW.yaw_prev_not_empty) {
    rtDW.yaw_prev = cphi;
    rtDW.yaw_prev_not_empty = true;
  }

  rtb_Err_Pitch = roll_acc_est_tmp / cosf(rtDW.pitch_prev) * 0.002F +
    rtDW.yaw_prev;
  rtDW.cphi_p = rt_atan2f_snf(0.96F * sinf(rtb_Err_Pitch) + 0.04000002F * sinf
    (cphi), 0.96F * cosf(rtb_Err_Pitch) + 0.04000002F * cosf(cphi));
  rtDW.roll_prev = rtDW.roll_acc_est;
  rtDW.pitch_prev = rtDW.pitch_acc_est;
  rtDW.yaw_prev = rtDW.cphi_p;

  /* Sum: '<S4>/Sum' incorporates:
   *  Constant: '<S4>/Constant'
   *  Gain: '<S218>/Gain'
   *  Inport: '<Root>/meas_X_accel'
   *  Inport: '<Root>/meas_Y_accel'
   *  Inport: '<Root>/meas_Z_accel'
   *  Product: '<S218>/Product'
   *  Product: '<S218>/Product1'
   *  Product: '<S218>/Product2'
   *  Product: '<S218>/Product3'
   *  Product: '<S218>/Product4'
   *  Sum: '<S218>/Sum'
   *  Trigonometry: '<S218>/Sin'
   *  Trigonometry: '<S218>/Sin1'
   */
  rtb_Err_Pitch = ((cphi_tmp * sphi * rtU.meas_accel_Y + -sth * rtU.meas_accel_X)
                   + cphi_tmp * cphi_tmp_0 * rtU.meas_accel_Z) - 9.81F;

  /* MATLAB Function: '<S4>/Kalman Filter' incorporates:
   *  Constant: '<S4>/Constant1'
   *  Inport: '<Root>/meas_Z_baro'
   */
  rtDW.A[0] = 1.0F;
  rtDW.A[3] = 0.002F;
  rtDW.A[6] = -2.0000002E-6F;
  rtDW.A[1] = 0.0F;
  rtDW.A[4] = 1.0F;
  rtDW.A[7] = -0.002F;
  rtDW.A[2] = 0.0F;
  rtDW.A[5] = 0.0F;
  rtDW.A[8] = 1.0F;
  roll_acc_est_tmp = 0.0F;
  cphi_tmp_0 = 0.0F;
  sphi = 0.0F;
  for (i = 0; i < 3; i++) {
    sth = rtDW.x[i];
    roll_acc_est_tmp += rtDW.A[3 * i] * sth;
    cphi_tmp_0 += rtDW.A[3 * i + 1] * sth;
    sphi += rtDW.A[3 * i + 2] * sth;
  }

  rtDW.K[2] = sphi;
  rtDW.K[1] = cphi_tmp_0;
  rtDW.K[0] = roll_acc_est_tmp;
  rtDW.fv[0] = 2.0000002E-6F * rtb_Err_Pitch;
  rtDW.fv[1] = 0.002F * rtb_Err_Pitch;
  rtDW.fv[2] = 0.0F * rtb_Err_Pitch;
  for (i = 0; i < 3; i++) {
    rtDW.x[i] = rtDW.K[i] + rtDW.fv[i];
    roll_acc_est_tmp = 0.0F;
    cphi_tmp_0 = 0.0F;
    sphi = 0.0F;
    for (y_tmp_1 = 0; y_tmp_1 < 3; y_tmp_1++) {
      A_tmp_0 = 3 * i + y_tmp_1;
      sth = rtDW.P_h[A_tmp_0];
      roll_acc_est_tmp += rtDW.A[3 * y_tmp_1] * sth;
      cphi_tmp_0 += rtDW.A[3 * y_tmp_1 + 1] * sth;
      sphi += rtDW.A[3 * y_tmp_1 + 2] * sth;
      rtDW.A_c[A_tmp_0] = 0.0F;
    }

    rtDW.A_m[3 * i + 2] = sphi;
    rtDW.A_m[3 * i + 1] = cphi_tmp_0;
    rtDW.A_m[3 * i] = roll_acc_est_tmp;
  }

  for (i = 0; i < 3; i++) {
    roll_acc_est_tmp = rtDW.A_c[3 * i];
    A_tmp_0 = 3 * i + 1;
    cphi_tmp_0 = rtDW.A_c[A_tmp_0];
    A_tmp = 3 * i + 2;
    sphi = rtDW.A_c[A_tmp];
    for (y_tmp_1 = 0; y_tmp_1 < 3; y_tmp_1++) {
      sth = rtDW.A[3 * y_tmp_1 + i];
      roll_acc_est_tmp += rtDW.A_m[3 * y_tmp_1] * sth;
      cphi_tmp_0 += rtDW.A_m[3 * y_tmp_1 + 1] * sth;
      sphi += rtDW.A_m[3 * y_tmp_1 + 2] * sth;
    }

    rtDW.A_c[A_tmp] = sphi;
    rtDW.A_c[A_tmp_0] = cphi_tmp_0;
    rtDW.A_c[3 * i] = roll_acc_est_tmp;
  }

  rtDW.A[0] = 4.0000013E-14F;
  rtDW.A[3] = 4.000001E-11F;
  rtDW.A[6] = 0.0F;
  rtDW.A[1] = 4.000001E-11F;
  rtDW.A[4] = 4.0000007E-8F;
  rtDW.A[7] = 0.0F;
  rtDW.A[2] = 0.0F;
  rtDW.A[5] = 0.0F;
  rtDW.A[8] = 8.000001E-5F;
  for (i = 0; i < 9; i++) {
    rtDW.P_h[i] = rtDW.A_c[i] + rtDW.A[i];
  }

  if (rtU.meas_Z_baro != rtDW.z_prev) {
    y_tmp[0] = 1;
    y_tmp_0[0] = 1;
    rtDW.K[0] = 0.0F;
    y_tmp[1] = 0;
    y_tmp_0[1] = 0;
    rtDW.K[1] = 0.0F;
    y_tmp[2] = 0;
    y_tmp_0[2] = 0;
    rtDW.K[2] = 0.0F;
    rtb_Err_Pitch = 0.0F;
    for (i = 0; i < 3; i++) {
      roll_acc_est_tmp = (rtDW.P_h[3 * i + 1] * 0.0F + (rtDW.P_h[3 * i] +
        rtDW.K[i])) + rtDW.P_h[3 * i + 2] * 0.0F;
      rtDW.K[i] = roll_acc_est_tmp;
      rtb_Err_Pitch += roll_acc_est_tmp * (float)y_tmp[i];
    }

    roll_acc_est_tmp = 0.0F;
    for (i = 0; i < 3; i++) {
      rtDW.K[i] = ((rtDW.P_h[i + 3] * 0.0F + rtDW.P_h[i]) + rtDW.P_h[i + 6] *
                   0.0F) / (rtb_Err_Pitch + 0.0169F);
      roll_acc_est_tmp += (float)y_tmp_0[i] * rtDW.x[i];
    }

    rtb_Err_Pitch = rtU.meas_Z_baro - roll_acc_est_tmp;
    rtDW.x[0] += rtDW.K[0] * rtb_Err_Pitch;
    rtDW.x[1] += rtDW.K[1] * rtb_Err_Pitch;
    rtDW.x[2] += rtDW.K[2] * rtb_Err_Pitch;
    for (i = 0; i < 9; i++) {
      rtDW.A[i] = 0.0F;
    }

    rtDW.A[0] = 1.0F;
    rtDW.A[4] = 1.0F;
    rtDW.A[8] = 1.0F;
    rtb_Err_Pitch = rtDW.K[0];
    roll_acc_est_tmp = rtDW.K[1];
    cphi_tmp_0 = rtDW.K[2];
    for (i = 0; i < 3; i++) {
      y_tmp_1 = y_tmp_0[i];
      rtDW.A_m[3 * i] = rtDW.A[3 * i] - rtb_Err_Pitch * (float)y_tmp_1;
      rtDW.A_c[3 * i] = 0.0F;
      A_tmp_0 = 3 * i + 1;
      rtDW.A_m[A_tmp_0] = rtDW.A[A_tmp_0] - roll_acc_est_tmp * (float)y_tmp_1;
      rtDW.A_c[A_tmp_0] = 0.0F;
      A_tmp_0 = 3 * i + 2;
      rtDW.A_m[A_tmp_0] = rtDW.A[A_tmp_0] - cphi_tmp_0 * (float)y_tmp_1;
      rtDW.A_c[A_tmp_0] = 0.0F;
    }

    for (i = 0; i < 3; i++) {
      roll_acc_est_tmp = rtDW.A_c[3 * i];
      A_tmp_0 = 3 * i + 1;
      cphi_tmp_0 = rtDW.A_c[A_tmp_0];
      A_tmp = 3 * i + 2;
      sphi = rtDW.A_c[A_tmp];
      for (y_tmp_1 = 0; y_tmp_1 < 3; y_tmp_1++) {
        sth = rtDW.P_h[3 * i + y_tmp_1];
        roll_acc_est_tmp += rtDW.A_m[3 * y_tmp_1] * sth;
        cphi_tmp_0 += rtDW.A_m[3 * y_tmp_1 + 1] * sth;
        sphi += rtDW.A_m[3 * y_tmp_1 + 2] * sth;
      }

      rtDW.A_c[A_tmp] = sphi;
      rtDW.A_c[A_tmp_0] = cphi_tmp_0;
      rtDW.A_c[3 * i] = roll_acc_est_tmp;
    }

    for (i = 0; i < 9; i++) {
      rtDW.P_h[i] = rtDW.A_c[i];
    }

    rtDW.z_prev = rtU.meas_Z_baro;
  }

  /* Sum: '<S1>/Sum3' incorporates:
   *  Inport: '<Root>/des_Yaw'
   *  MATLAB Function: '<S4>/AHRS_Complementary_Filter'
   */
  rtb_Err_Pitch = rtU.des_Yaw - rtDW.cphi_p;

  /* Trigonometry: '<S1>/Sin' */
  rtDW.cphi_p = sinf(rtb_Err_Pitch);

  /* Trigonometry: '<S1>/Cos' */
  cphi = cosf(rtb_Err_Pitch);

  /* Gain: '<S88>/Derivative Gain' incorporates:
   *  Gain: '<S100>/Proportional Gain'
   *  Inport: '<Root>/des_Roll'
   *  MATLAB Function: '<S4>/AHRS_Complementary_Filter'
   *  Sum: '<S1>/Sum2'
   */
  roll_acc_est_tmp = (rtU.des_Roll - rtDW.roll_acc_est) * 30.0F;

  /* Gain: '<S98>/Filter Coefficient' incorporates:
   *  DiscreteIntegrator: '<S90>/Filter'
   *  Gain: '<S88>/Derivative Gain'
   *  Sum: '<S90>/SumD'
   */
  rtDW.roll_acc_est = (roll_acc_est_tmp - rtDW.Filter_DSTATE) * 100.0F;

  /* Sum: '<S1>/Sum1' incorporates:
   *  Inport: '<Root>/des_Pitch'
   *  MATLAB Function: '<S4>/AHRS_Complementary_Filter'
   */
  rtb_Err_Pitch = rtU.des_Pitch - rtDW.pitch_acc_est;

  /* Gain: '<S46>/Filter Coefficient' incorporates:
   *  DiscreteIntegrator: '<S38>/Filter'
   *  Gain: '<S36>/Derivative Gain'
   *  Sum: '<S38>/SumD'
   */
  rtDW.pitch_acc_est = (15.0F * rtb_Err_Pitch - rtDW.Filter_DSTATE_f) * 100.0F;

  /* Update for DiscreteTransferFcn: '<S1>/Discrete Transfer Fcn' incorporates:
   *  MATLAB Function: '<S4>/Kalman Filter'
   */
  rtDW.DiscreteTransferFcn_states = rtDW.x[1] - -0.9874216F *
    rtDW.DiscreteTransferFcn_states;

  /* Update for DiscreteIntegrator: '<S90>/Filter' */
  rtDW.Filter_DSTATE += 0.002F * rtDW.roll_acc_est;

  /* Update for DiscreteIntegrator: '<S38>/Filter' */
  rtDW.Filter_DSTATE_f += 0.002F * rtDW.pitch_acc_est;

  /* Outport: '<Root>/Thrust' incorporates:
   *  Constant: '<S2>/Proportional'
   *  Inport: '<Root>/des_Altitude'
   *  MATLAB Function: '<S4>/Kalman Filter'
   *  Product: '<S2>/Product'
   *  Sum: '<S1>/Sum'
   *  Sum: '<S2>/Sum'
   */
  rtY.Thrust = (rtU.des_Altitude - rtDW.x[0]) * 110.0F - rtb_Product1;

  /* Outport: '<Root>/Roll' incorporates:
   *  Sum: '<S104>/Sum'
   */
  rtY.Roll = roll_acc_est_tmp + rtDW.roll_acc_est;

  /* Outport: '<Root>/Pitch' incorporates:
   *  Gain: '<S48>/Proportional Gain'
   *  Sum: '<S52>/Sum'
   */
  rtY.Pitch = 30.0F * rtb_Err_Pitch + rtDW.pitch_acc_est;

  /* Outport: '<Root>/Yaw' incorporates:
   *  Gain: '<S152>/Proportional Gain'
   *  Gain: '<S204>/Proportional Gain'
   *  Inport: '<Root>/meas_Yaw_rate'
   *  Sum: '<S3>/Sum'
   *  Trigonometry: '<S1>/Atan2'
   */
  rtY.Yaw = 220.0F * rt_atan2f_snf(rtDW.cphi_p, cphi) - 70.0F * rtU.meas_Yawl;

  /* End of Outputs for SubSystem: '<Root>/Controller' */
}

/* Model initialize function */
void Controller_initialize(void)
{
  {
    int32_t i;

    /* SystemInitialize for Atomic SubSystem: '<Root>/Controller' */
    /* SystemInitialize for MATLAB Function: '<S4>/Kalman Filter' */
    for (i = 0; i < 9; i++) {
      rtDW.P_h[i] = 0.0F;
    }

    rtDW.P_h[0] = 10.0F;
    rtDW.P_h[4] = 10.0F;
    rtDW.P_h[8] = 1.0F;

    /* End of SystemInitialize for MATLAB Function: '<S4>/Kalman Filter' */
    /* End of SystemInitialize for SubSystem: '<Root>/Controller' */
  }
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */

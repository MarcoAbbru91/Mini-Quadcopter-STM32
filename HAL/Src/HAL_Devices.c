/*
 * HAL_Devices.c
 *
 *  Created on: 12 mar 2026
 *      Author: marco91
 */

#include "HAL_Devices.h"
#include "Controller.h"



/****************************************************************************
DEFINES
****************************************************************************/
#define MAX_ALT_M    2.0f // Set max "target" height to 2 meters. But considering that I am keeping the App's default sensitivity, throttle can only reache about 0.5, so the highest target can be about 1 meter


#define MAX_TILT_RAD 0.35f // Max desired roll/pitch angle at full stick deflection: 0.35 rad = ~20 deg. With the App's default sensitivity (stick reaches about +-0.5) the max is about +-10 deg


////* TODO remove the following three parameters as soon as the Simulink controller is updated *////
#define MAX_YAW_RATE_RADPS   1.57f        // Turn rate at full stick deflection: 1.57 rad/s = 90 deg/s
#define CONTROL_LOOP_PERIOD  0.002f       // Period of the control loop in main.c (2ms)
#define PI                   3.14f


static float Yaw_Setpoint_rad = 0.0f;    // Desired heading passed to the controller

#define HOVER_FF_RADPS   756.5f   // Equal to "Hover_FeedForward" used in Quadcopter_Commands.m and consequently in the Simulink model
#define OMEGA_MAX_RADPS  1400.0f  // motor speed at 100% PWM (value taken over from the simulation. TODO verify on real HW)


/****************************************************************************
GLOBAL VARIABLES
****************************************************************************/
float PWM_Mot1 = 0.0f;
float PWM_Mot2 = 0.0f;
float PWM_Mot3 = 0.0f;
float PWM_Mot4 = 0.0f;

uint8_t Calib_Failed = 0U; // Different from 0 if any sensor initialization/calibration failed. In that case, motors are not started



/*void Devices_Init()
{
	LPS22HH_Pressure_Init();

	LIS2MDL_Magnetom_Init();

	LSSM6DSL_Acc_Imu_Init();
}*/


static inline void Assign_Controller_Inputs(float throttle, float yaw, float roll, float pitch, IMU_data_conv_t IMU_meas_converted, float Altitude_m, Magnetom_data_conv_t Magnetom_meas_converted)
{
	// "minus" signs below to keep the NED (North-East-Down) convention used also in the Simulink model (i.e. "-X" meters altitude would mean "+X" meters up)
	rtU.des_Altitude   = ((-throttle) * MAX_ALT_M);            // "throttle" has no meas units, it just gives the info about how the joystick was "pushed"
  	rtU.des_Roll       = roll  * MAX_TILT_RAD;                 // Stick -1..1 -> desired angle in radians (the controller expects radians)
  	rtU.des_Pitch      = pitch * MAX_TILT_RAD;                 // Stick -1..1 -> desired angle in radians (the controller expects radians)
  	rtU.des_Yaw        = yaw;                                  // Already a heading in radians (see Update_Controller_Inputs)
  	rtU.meas_Roll      = IMU_meas_converted.Gyroscope_x_radps;
  	rtU.meas_Pitch     = IMU_meas_converted.Gyroscope_y_radps;
  	rtU.meas_Yawl      = IMU_meas_converted.Gyroscope_z_radps;
  	rtU.meas_Z_baro    = (-Altitude_m);
	rtU.meas_accel_X   = IMU_meas_converted.Accelerom_x_mps2;
	rtU.meas_accel_Y   = IMU_meas_converted.Accelerom_y_mps2;
	rtU.meas_accel_Z   = IMU_meas_converted.Accelerom_z_mps2;
	rtU.meas_X_magneto = Magnetom_meas_converted.Magnetic_x_Gauss;
	rtU.meas_Y_magneto = Magnetom_meas_converted.Magnetic_y_Gauss;
	rtU.meas_Z_magneto = Magnetom_meas_converted.Magnetic_z_Gauss;
}

uint8_t Update_Controller_Inputs(const IMU_raw_t *pIMU_raw, const uint32_t *pPressure_raw, const Magnetom_raw_t *pMagnetom_raw, IMU_data_conv_t *pIMU_converted, float *pPressure_hPa, Magnetom_data_conv_t *pMagnetom_Gauss, BLE_RC_t *pBLE_RC)
{
	float thr;
    float yaw;
    float roll;
    float pitch;
	float Altitude_m;
	uint8_t Motors_Enabled;

	IMU_Data_Conversion(pIMU_raw, pIMU_converted); // no need for "&" for IMU_raw: from function input parameter is already received as "address"

	LPS22HH_Data_Conversion(pPressure_raw, pPressure_hPa); // no need for "&" for Pressure_raw: from function input parameter is already received as "address"
	Altitude_m = 44330.0f * (1.0f - powf(*pPressure_hPa / p0_hPa, 0.1903f));   // Formula I used also in Simulink in the sensor model to convert pressure into meters
	
	LIS2MDL_Data_Conversion(pMagnetom_raw, pMagnetom_Gauss); // no need for "&" for Pressure_raw: from function input parameter is already received as "address"

	/* If a sensor calibration failed at startup or if the BLE App is not connected or not yet armed by the user or if since 1 second no inputs from the App are received */
	if ((Calib_Failed != 0U) || (connected == 0) || (pBLE_RC->armed == 0) ||
        ((HAL_GetTick() - pBLE_RC->last_rx_ms) > RC_TIMEOUT_MS)) // The subtraction is done in modulo 2^32, therefore the "wrap-around" is automatically handled
	{
    	//Stop_Motors();
		thr   = 0;
		roll  = 0;
		pitch = 0;
		Motors_Enabled = MOTORS_STOPPED;
		/* The function "Stop_Motors" is now called from one place only, i.e. in the while(1) */

		/* While disarmed, the heading setpoint follows the current estimated heading.
		   At arming the drone therefore holds the heading it has, instead of turning towards heading 0.
		   rtDW.yaw_prev is the persistent state of the AHRS_Complementary_Filter (MATLAB Function block in Simulink):
		   after each Controller_step() it holds the filtered yaw estimate.
		   TODO: replace with a dedicated outport when the Simulink yaw controller is updated (internal names can change after regenerating code) */
		Yaw_Setpoint_rad = rtDW.yaw_prev;
	}
	else
	{
		float yaw_stick;

    	thr       = pBLE_RC->throttle / 255.0f;               /*  0..1 */
    	yaw_stick = ((int16_t)pBLE_RC->yaw   - 128) / 128.0f; /* -1..1 */
    	roll      = ((int16_t)pBLE_RC->roll  - 128) / 128.0f; /* -1..1 */
    	pitch     = ((int16_t)pBLE_RC->pitch - 128) / 128.0f; /* -1..1 */
		Motors_Enabled = MOTORS_RUNNING;

		/* Currently the Simulink controller expects an absolute heading, i.e. des_Yaw, in radiants.
		   TODO: change controller so that the yaw stick on the BLE Drone App sets a turn/yaw rate.
           
		   As a temporary fix, in firmware I integrate the stick into a heading setpoint (I will then remove this integration).
		   With yaw stick changed in the App, integrate it into the heading setpoint. With stick centered -> heading is held */
		Yaw_Setpoint_rad += yaw_stick * MAX_YAW_RATE_RADPS * CONTROL_LOOP_PERIOD;
		/* Keep the setpoint within +-pi (the controller wraps the error anyway, this avoids growing float values) */
		if (Yaw_Setpoint_rad >  PI) Yaw_Setpoint_rad -= 2.0f * PI;
		if (Yaw_Setpoint_rad < -PI) Yaw_Setpoint_rad += 2.0f * PI;
	}

	yaw = Yaw_Setpoint_rad;

	/* assign BLE commands to controller "input desired" data */
	Assign_Controller_Inputs(thr, yaw, roll, pitch, *pIMU_converted, Altitude_m, *pMagnetom_Gauss); // Can pass by value, I will not modify the passed parameters

	return Motors_Enabled;
}

static float Speed_To_PWM(float omega)
{
    float speed = -omega;   // convention is NED, i.e. negative speed = lift
    if (speed < 0.0f)            speed = 0.0f;
    if (speed > OMEGA_MAX_RADPS) speed = OMEGA_MAX_RADPS;

	/* The drone is using brushed DC motors. A brushed DC motor's steady-state speed is roughly proportional to its voltage, and therefore to the PWM duty cycle
	   %PWM = 100 · speed / OMEGA_MAX, where OMEGA_MAX is the motor speed at 100 % duty */
	float PWM_Percent = 100.0f * speed / OMEGA_MAX_RADPS;
    
	return PWM_Percent;
}

void Update_Motor_PWM(float *PWM_Mot1, float *PWM_Mot2, float *PWM_Mot3, float *PWM_Mot4)
{
	const float T = rtY.Thrust;
	const float R = rtY.Roll;
	const float P = rtY.Pitch;
	const float Y = rtY.Yaw;

	/* Convert controller outputs (thrust, roll, pitch, yaw) into PWM values */
	*PWM_Mot1 = Speed_To_PWM(-HOVER_FF_RADPS + 0.5f * (T - R - P - Y)); // Among the parenthesis is the calculation of omega, which takes into account the feedforward term and the motor mixing algorithm
	*PWM_Mot2 = Speed_To_PWM(-HOVER_FF_RADPS + 0.5f * (T + R - P + Y)); // Among the parenthesis is the calculation of omega, which takes into account the feedforward term and the motor mixing algorithm
	*PWM_Mot3 = Speed_To_PWM(-HOVER_FF_RADPS + 0.5f * (T + R + P - Y)); // Among the parenthesis is the calculation of omega, which takes into account the feedforward term and the motor mixing algorithm
	*PWM_Mot4 = Speed_To_PWM(-HOVER_FF_RADPS + 0.5f * (T - R + P + Y)); // Among the parenthesis is the calculation of omega, which takes into account the feedforward term and the motor mixing algorithm

	/* Set new PWM values, i.e. update timers' values. Update average voltage sent to the DC motors */
	TIM4_CCR1 = (uint16_t)((*PWM_Mot1 * MAX_DC) / 100.0f); // PWM_Mot : 100 = DC(CCRx) : MAX_DC
	TIM4_CCR2 = (uint16_t)((*PWM_Mot2 * MAX_DC) / 100.0f); // PWM_Mot : 100 = DC(CCRx) : MAX_DC
	TIM4_CCR3 = (uint16_t)((*PWM_Mot3 * MAX_DC) / 100.0f); // PWM_Mot : 100 = DC(CCRx) : MAX_DC
	TIM4_CCR4 = (uint16_t)((*PWM_Mot4 * MAX_DC) / 100.0f); // PWM_Mot : 100 = DC(CCRx) : MAX_DC
}

void Stop_Motors()
{
	/* Set PWM Motors to 0 */
	TIM4_CCR1 = 0;
	TIM4_CCR2 = 0;
	TIM4_CCR3 = 0;
	TIM4_CCR4 = 0;
}

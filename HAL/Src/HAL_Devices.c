/*
 * HAL_Devices.c
 *
 *  Created on: 12 mar 2026
 *      Author: marco91
 */

#include "HAL_Devices.h"
#include "Controller.h"


#define MAX_ALT_M    2.0f // Set max "target" height to 2 meters. But considering that I am keeping the App's default sensitivity, throttle can only reache about 0.5, so the highest target can be about 1 meter

static float p0_hPa = 982.0f; // Ground reference pressure in Stuttgart



/*void Devices_Init()
{
	LPS22HH_Pressure_Init();

	LIS2MDL_Magnetom_Init();

	LSSM6DSL_Acc_Imu_Init();
}*/


static inline void Assign_Controller_Inputs(float throttle, float yaw, float roll, float pitch, IMU_data_conv_t IMU_meas_converted, float Altitude_m, Magnetom_data_conv_t Magnetom_meas_converted)
{
	// "minus" signs below to keep the NED (North-East-Down) convention used also in the Simulink model (i.e. "-X" meters altitude would mean "+X" meters up)
	rtU.des_Altitude   = ((-throttle) * MAX_ALT_M); // "throttle" has no meas units, it just gives the info about how the joystick was "pushed"
  	rtU.des_Roll       = roll;
  	rtU.des_Pitch      = pitch;
  	rtU.des_Yaw        = yaw;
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
	uint8_t Motors_Enabled;
	float Altitude_m;

	IMU_Data_Conversion(pIMU_raw, pIMU_converted); // no need for "&" for IMU_raw: from function input parameter is already received as "address"

	LPS22HH_Data_Conversion(pPressure_raw, pPressure_hPa); // no need for "&" for Pressure_raw: from function input parameter is already received as "address"
	Altitude_m = 44330.0f * (1.0f - powf(*pPressure_hPa / p0_hPa, 0.1903f));   // Formula I used also in Simulink in the sensor model to convert pressure into meters
	
	LIS2MDL_Data_Conversion(pMagnetom_raw, pMagnetom_Gauss); // no need for "&" for Pressure_raw: from function input parameter is already received as "address"

	/* If the BLE App is not connected or not yet armed by the user or if since 1 second no inputs from the App are received */
	if ((connected == 0) || (pBLE_RC->armed == 0) ||
        ((HAL_GetTick() - pBLE_RC->last_rx_ms) > RC_TIMEOUT_MS)) // The subtraction is done in modulo 2^32, therefore the "wrap-around" is automatically handled
	{
    	//Stop_Motors();
		thr   = 0;
		yaw   = 0;
		roll  = 0;
		pitch = 0;
		Motors_Enabled = MOTORS_STOPPED;
		/* The function "Stop_Motors" is now called from one place only, i.e. in the while(1) */
	}
	else
	{
    	thr   = pBLE_RC->throttle / 255.0f;               /*  0..1 */
    	yaw   = ((int16_t)pBLE_RC->yaw   - 128) / 128.0f; /* -1..1 */
    	roll  = ((int16_t)pBLE_RC->roll  - 128) / 128.0f; /* -1..1 */
    	pitch = ((int16_t)pBLE_RC->pitch - 128) / 128.0f; /* -1..1 */
		Motors_Enabled = MOTORS_RUNNING;
	}

	/* assign BLE commands to controller "input desired" data */
	Assign_Controller_Inputs(thr, yaw, roll, pitch, *pIMU_converted, Altitude_m, *pMagnetom_Gauss); // Can pass by value, I will not modify the passed parameters

	return Motors_Enabled;
}

void Update_Motor_PWM(float *PWM_Mot1, float *PWM_Mot2, float *PWM_Mot3, float *PWM_Mot4)
{
	/* Convert controller outputs (thrust, roll, pitch, yaw) into PWM values */
	//PWM_Mot1 = ;
	//PWM_Mot2 = ;
	//PWM_Mot3 = ;
	//PWM_Mot4 = ;

	if(*PWM_Mot1 > 100.0f) *PWM_Mot1 = 100.0f;
	if(*PWM_Mot1 < 0.0f)   *PWM_Mot1 = 0.0f;
	if(*PWM_Mot2 > 100.0f) *PWM_Mot2 = 100.0f;
	if(*PWM_Mot2 < 0.0f)   *PWM_Mot2 = 0.0f;
	if(*PWM_Mot3 > 100.0f) *PWM_Mot3 = 100.0f;
	if(*PWM_Mot3 < 0.0f)   *PWM_Mot3 = 0.0f;
	if(*PWM_Mot4 > 100.0f) *PWM_Mot4 = 100.0f;
	if(*PWM_Mot4 < 0.0f)   *PWM_Mot4 = 0.0f;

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

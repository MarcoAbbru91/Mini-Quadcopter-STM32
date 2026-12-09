/*
 * HAL_Devices.c
 *
 *  Created on: 12 mar 2026
 *      Author: marco91
 */

#include "HAL_Devices.h"


/*void Devices_Init()
{
	LPS22HH_Pressure_Init();

	LIS2MDL_Magnetom_Init();

	LSSM6DSL_Acc_Imu_Init();
}*/


void Update_Controller_Inputs(const IMU_raw_t *pIMU_raw, const uint32_t *pPressure_raw, const Magnetom_raw_t *pMagnetom_raw, IMU_data_conv_t *pIMU_converted, float *pPressure_hPa, Magnetom_data_conv_t *pMagnetom_Gauss)
{
	IMU_Data_Conversion(pIMU_raw, pIMU_converted); // no need for "&" for IMU_raw: from function input parameter is already received as "address"

	LPS22HH_Data_Conversion(pPressure_raw, pPressure_hPa); // no need for "&" for Pressure_raw: from function input parameter is already received as "address"

	LIS2MDL_Data_Conversion(pMagnetom_raw, pMagnetom_Gauss); // no need for "&" for Pressure_raw: from function input parameter is already received as "address"

	/* assign BLE commands to controller "input desired" data */
	//Assign_Controller_Inputs();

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
	TIM4_CCR1 = 0;
	TIM4_CCR2 = 0;
	TIM4_CCR3 = 0;
	TIM4_CCR4 = 0;

}

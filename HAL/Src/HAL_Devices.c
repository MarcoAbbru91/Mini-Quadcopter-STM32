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

void Update_Motor_Inputs()
{
	/* Convert controller outputs (thrust, roll, pitch, yaw) into PWM values */
	//PWM_Mot1 = ;
	//PWM_Mot2 = ;
	//PWM_Mot3 = ;
	//PWM_Mot4 = ;
}

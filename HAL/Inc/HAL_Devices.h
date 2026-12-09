/*
 * HAL_Devices.h
 *
 *  Created on: 12 mar 2026
 *      Author: marco91
 */

#ifndef HAL_INC_HAL_DEVICES_H_
#define HAL_INC_HAL_DEVICES_H_


#include "LSM6DSR.h"
#include "LPS22HH.h"
#include "LIS2MDL.h"


//void Devices_Init();

void Update_Controller_Inputs(const IMU_raw_t *pIMU_raw, const uint32_t *pPressure_raw, const Magnetom_raw_t *pMagnetom_raw, IMU_data_conv_t *pIMU_converted, float *pPressure_hPa, Magnetom_data_conv_t *pMagnetom_Gauss);
void Update_Motor_PWM(float *PWM_Mot1, float *PWM_Mot2, float *PWM_Mot3, float *PWM_Mot4);
void Stop_Motors();


#endif /* HAL_INC_HAL_DEVICES_H_ */

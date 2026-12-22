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
#include "Sensor_service.h"


/****************************************************************************
DEFINES
****************************************************************************/
#define MOTORS_STOPPED   0x00
#define MOTORS_RUNNING   0x01



/****************************************************************************
GLOBAL VARIABLES
****************************************************************************/
extern float PWM_Mot1;
extern float PWM_Mot2;
extern float PWM_Mot3;
extern float PWM_Mot4;

extern uint8_t Calib_Failed; // Different from 0 if any sensor initialization/calibration failed. In that case, motors are not started


//void Devices_Init();

uint8_t Update_Controller_Inputs(const IMU_raw_t *pIMU_raw, const uint32_t *pPressure_raw, const Magnetom_raw_t *pMagnetom_raw, IMU_data_conv_t *pIMU_converted, float *pPressure_hPa, Magnetom_data_conv_t *pMagnetom_Gauss, BLE_RC_t *pBLE_RC);
void Update_Motor_PWM(float *PWM_Mot1, float *PWM_Mot2, float *PWM_Mot3, float *PWM_Mot4);
void Stop_Motors();


#endif /* HAL_INC_HAL_DEVICES_H_ */

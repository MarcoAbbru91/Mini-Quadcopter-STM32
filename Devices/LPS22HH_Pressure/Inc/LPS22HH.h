/*
 * LPS22HH.h
 *
 *  Created on: Mar 10, 2026
 *      Author: marco91
 */

#ifndef DEVICES_LPS22HH_PRESSURE_INC_LPS22HH_H_
#define DEVICES_LPS22HH_PRESSURE_INC_LPS22HH_H_


#include "GPIO.h"
#include "Timer.h"
#include "SPI.h"


/****************************************************************************
DEFINES
****************************************************************************/

/* Registers definition */
#define CTRL_REG1     (0x10U)
#define CTRL_REG1_VAL (0x4EU)  // 01001110  -> ODR=50Hz, EN_LPFP=1 and LPFP_CFG=1 for bandwidth==ODR/20, BDU=1 (the 3 output bytes always belong to the same sample. PRESSURE_OUT_H must be read last)

#define CTRL_REG2     (0x11U)
#define CTRL_REG2_VAL (0x00U)  // No reboot, no one-shot

#define CTRL_REG3     (0x12U)
#define CTRL_REG3_VAL (0x00U)  // No sensor's interrupts used. Read pressure periodically every 100ms using SysTick timer

#define FIFO_CTRL     (0x13U)
#define FIFO_CTRL_VAL (0x00)  // FIFO not used/bypassed. Pressure read periodically

#define PRESSURE_OUT_XL (0x28U) // Output register
#define PRESSURE_OUT_L  (0x29U) // Output register
#define PRESSURE_OUT_H  (0x2AU) // Output register


#define LPS22HH_CS_HIGH()  (GPIOC_BSRR = (1UL << GPIOC_BSRR_BS_13_OFFSET))/* Set CS pin high */
#define LPS22HH_CS_LOW()   (GPIOC_BSRR = (1UL << GPIOC_BSRR_BR_13_OFFSET))/* Set CS pin low */


#define PRESSURE_SENSITIVITY  (4096.0f)  // Sensitivity value (in LSB/hPa) according to the datasheet


#define P0_DEFAULT_HPA      1013.25f // Standard sea-level pressure, used only if calibration fails


/****************************************************************************
GLOBAL VARIABLES
****************************************************************************/

extern uint32_t Pressure_raw;
extern float Pressure_hPa;

extern float p0_hPa; // Ground reference pressure: altitude is 0m where the drone was powered on



/****************************************************************************
FUNCTIONS PROTOTYPES
****************************************************************************/

/* Pressure Init function */
void LPS22HH_Pressure_Init(void);

/* Calibration function for pressure sensor */
uint8_t Calibrate_Ground_Pressure(void);

/* Pressure periodic task */
void LPS22HH_Pressure_Task(uint32_t *pPressure_raw);


void LPS22HH_Data_Conversion(const uint32_t *pPressure_raw, float *pPressure_hPa); // "inline" keyword kept only in .c file, since compilation uses "-std=gnu11", and consequently the C99/C11 inline rules apply


#endif /* DEVICES_LPS22HH_PRESSURE_INC_LPS22HH_H_ */

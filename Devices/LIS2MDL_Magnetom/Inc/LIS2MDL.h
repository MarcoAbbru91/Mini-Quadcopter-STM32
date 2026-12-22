/*
 * LIS2MDL.h
 *
 *  Created on: Jul 30, 2026
 *      Author: marco91
 */

#ifndef DEVICES_LIS2MDL_MAGNETOM_INC_LIS2MDL_H_
#define DEVICES_LIS2MDL_MAGNETOM_INC_LIS2MDL_H_


#include "GPIO.h"
#include "I2C.h"


/****************************************************************************
DEFINES
****************************************************************************/

/* I2C magnetometer (slave) default address */
#define LIS2MDL_I2C_ADDR  (0x1EU) // This value can be found on the back of the sensor's PCB


/* Registers definition */
#define OFFSET_X_REG_L (0x45U) // Hard-iron register
#define OFFSET_X_REG_H (0x46U) // Hard-iron register
#define OFFSET_Y_REG_L (0x47U) // Hard-iron register
#define OFFSET_Y_REG_H (0x48U) // Hard-iron register
#define OFFSET_Z_REG_L (0x49U) // Hard-iron register
#define OFFSET_Z_REG_H (0x4AU) // Hard-iron register

#define CFG_REG_A      (0x60U)
#define CFG_REG_A_VAL  (0x88U) // 10001000 -> ODR=50Hz, COMP_TEMP_EN=1 (Temp compensation enabled), Continuous mode

#define CFG_REG_B      (0x61U)
#define CFG_REG_B_VAL  (0x03U) // 00000011 -> OFF_CANC=1 (Offset cancellation uses the internal set/reset pulse to null out sensor offset drift over temperature - recommended by ST for continuous mode), Digital filter enabled

#define CFG_REG_C      (0x62U)
#define CFG_REG_C_VAL  (0x10U) // BDU=1 (reading incorrect data is avoided when the user reads asynchronously)

#define OUTX_L_REG     (0x68U) // Output register
#define OUTX_H_REG     (0x69U) // Output register
#define OUTY_L_REG     (0x6AU) // Output register
#define OUTY_H_REG     (0x6BU) // Output register
#define OUTZ_L_REG     (0x6CU) // Output register
#define OUTZ_H_REG     (0x6DU) // Output register



#define NUM_OUTPUT_REG   6U



#define MAGNETIC_SENSITIVITY  (0.0015f) // Sensitivity value is 1.5 mGauss/LSB according to the datasheet


/* Hard-iron calibration.
   The offsets come from the drone's own magnets/metal (motors, battery, PCB), which rotate together with the sensor.
   They are therefore constant for a given drone: measure them ONCE with LIS2MDL_Magnetom_Calibrate()
   (set MAG_CALIB_AT_STARTUP to 1, rotate the drone, read Mag_Offset_LSB[] in the debugger), paste the values below,
   and set MAG_CALIB_AT_STARTUP back to 0.
   The sensor's OFFSET_x_REG registers lose their content at power-off: LIS2MDL_Magnetom_Init() writes these values
   at every start-up, and the sensor then subtracts them from its output by itself. Re-measure only if you change hardware (motors, battery, sensor position). */
#define MAG_HARD_IRON_X_LSB         (0)
#define MAG_HARD_IRON_Y_LSB         (0)
#define MAG_HARD_IRON_Z_LSB         (0)

#define MAG_CALIB_AT_STARTUP        0       // 1 = run LIS2MDL_Magnetom_Calibrate() at start-up (rotate the drone during it!)
#define MAG_CALIB_SAMPLES           1000U   // 1000 x 20ms = ~20s of rotation
#define MAG_CALIB_SAMPLE_PERIOD_MS  20.0f   // ODR = 50Hz -> a new sample every 20ms
#define MAG_CALIB_MIN_SPAN_LSB      400     // Earth field ~0.48 G -> a full rotation spans ~640 LSB per axis. Less means the drone was not rotated enough

/* LIS2MDL_Magnetom_Calibrate() return values */
#define MAG_CALIB_OK                (0x00U)
#define MAG_CALIB_ERR_NOT_ROTATED   (0x01U) // Not all axes saw enough rotation: offsets not updated
#define MAG_CALIB_ERR_I2C           (0x02U) // Hard-iron registers could not be written


/****************************************************************************
GLOBAL VARIABLES
****************************************************************************/

//#define NULL         ((void *)0)
typedef struct
{
	int16_t Magnetic_x_raw;
	int16_t Magnetic_y_raw;
	int16_t Magnetic_z_raw;
} Magnetom_raw_t;

extern Magnetom_raw_t Magnetom_raw;


typedef struct
{
	float Magnetic_x_Gauss;
	float Magnetic_y_Gauss;
	float Magnetic_z_Gauss;
} Magnetom_data_conv_t;

extern Magnetom_data_conv_t Magnetom_Gauss;



/****************************************************************************
FUNCTIONS PROTOTYPES
****************************************************************************/

/* Magnetometer Init function */
uint8_t LIS2MDL_Magnetom_Init();

/* Magnetometer periodic task */
void LIS2MDL_Magnetom_Task(Magnetom_raw_t *pMagnetom_raw);

void LIS2MDL_Data_Conversion(const Magnetom_raw_t *pMagnetom_raw, Magnetom_data_conv_t *pMagnetom_Gauss);

/* Magnetometer hard-iron calibration. Blocking, ~20s: rotate the drone slowly in all directions while it runs */
uint8_t LIS2MDL_Magnetom_Calibrate(void);


#endif /* DEVICES_LIS2MDL_MAGNETOM_INC_LIS2MDL_H_ */

/*
 * LSM6DSR.h
 *
 *  Created on: 12 mar 2026
 *      Author: marco91
 */

#ifndef DEVICES_LSM6DSR_ACCEL_IMU_INC_LSM6DSR_H_
#define DEVICES_LSM6DSR_ACCEL_IMU_INC_LSM6DSR_H_


#include "GPIO.h"
#include "Timer.h"
#include "SPI.h"


/****************************************************************************
DEFINES
****************************************************************************/

/* Registers definition */
#define CTRL1_XL      (0x10U)   // Accelerometer configuration
#define CTRL1_XL_VAL  (0x6AU)   // 01101010 -> ODR = 416Hz, FS = ±4g, LowPass Filter LPF2 enabled

#define CTRL2_G       (0x11U)   // Gyroscope configuration
#define CTRL2_G_VAL   (0x6CU)   // 01101100 -> ODR = 416Hz, FS = ±2000 dps

#define CTRL3_C       (0x12U)   // Interface settings
#define CTRL3_C_VAL   (0x44U)   // 01000100 -> BDU=1 (avoid partial register update), IF_INC=1 (allows multi-bytes read)

#define CTRL4_C       (0x13U)   // Filter / SPI configuration
#define CTRL4_C_VAL   (0x04U)   // 00000100 -> i2c disabled

#define CTRL8_XL      (0x17U)   // Accelerometer filtering
#define CTRL8_XL_VAL  (0x80U)   // 10000000 -> Low-pass filtering enabled. LPF2 cutoff = ODR/100 = 4Hz


#define GYRO_OUTX_L_G  (0x22U) // Output register - L=Low byte
#define GYRO_OUTX_H_G  (0x23U) // Output register - H=High byte
#define GYRO_OUTY_L_G  (0x24U) // Output register
#define GYRO_OUTY_H_G  (0x25U) // Output register
#define GYRO_OUTZ_L_G  (0x26U) // Output register
#define GYRO_OUTZ_H_G  (0x27U) // Output register
#define ACCE_OUTX_L_XL (0x28U) // Output register
#define ACCE_OUTX_H_XL (0x29U) // Output register
#define ACCE_OUTY_L_XL (0x2AU) // Output register
#define ACCE_OUTY_H_XL (0x2BU) // Output register
#define ACCE_OUTZ_L_XL (0x2CU) // Output register
#define ACCE_OUTZ_H_XL (0x2DU) // Output register


#define LSM6DSR_CS_HIGH()  (GPIOA_BSRR = (1UL << GPIOA_BSRR_BS_8_OFFSET))/* Set CS pin high */
#define LSM6DSR_CS_LOW()   (GPIOA_BSRR = (1UL << GPIOA_BSRR_BR_8_OFFSET))/* Set CS pin low */


#define DEG_TO_RAD           (0.017453293f) // pi / 180
#define GRAVITY_MPS2         (9.81f)        // Same value used by the Simulink model (Quadcopter_Commands.m and Controller.c)

#define GYRO_SENSITIVITY_DPS (0.07f)        // Sensitivity is 70 mdps/LSB according to the datasheet (FS = +-2000 dps), where dps=degree per second
#define ACCEL_SENSITIVITY_G  (0.000122f)    // Sensitivity is 0.122 mg/LSB according to the datasheet (FS = +-4g)

#define GYRO_SENSITIVITY     (GYRO_SENSITIVITY_DPS * DEG_TO_RAD)   // LSB -> rad/s  (the controller works in radians)
#define ACCEL_SENSITIVITY    (ACCEL_SENSITIVITY_G * GRAVITY_MPS2)  // LSB -> m/s^2  (the controller subtracts 9.81 m/s^2 from the vertical acceleration)


/* Start-up calibration (drone must stand still and level) */
#define IMU_CALIB_SETTLE_MS          300.0f  // Wait for gyro turn-on (~70ms) and accel LPF2 (4Hz cutoff) to settle
#define IMU_CALIB_SAMPLES            500U    // Number of averaged samples (500 x 3ms = 1.5s)
#define IMU_CALIB_SAMPLE_PERIOD_MS   3.0f    // ODR = 416Hz -> new sample every 2.4ms, so each read gets a fresh sample
#define GYRO_CALIB_MAX_SPREAD_LSB    60      // ~4 dps. A larger min-max spread means the drone moved during calibration
#define ACCEL_1G_LSB                 (1.0f / ACCEL_SENSITIVITY_G)  // 1g expressed in LSB (~8197 LSB at +-4g)
#define ACCEL_CALIB_MAX_TILT_LSB     (0.10f * ACCEL_1G_LSB)        // Max 0.1g on X/Y (~6 deg tilt), otherwise not level
#define ACCEL_CALIB_1G_TOL_LSB       (0.15f * ACCEL_1G_LSB)        // Z must read 1g +- 0.15g

/* LSM6DSR_IMU_Calibrate() return values (bit mask) */
#define IMU_CALIB_OK                 (0x00U)
#define IMU_CALIB_ERR_MOVED          (0x01U) // Drone moved: gyro and accel offsets not updated
#define IMU_CALIB_ERR_NOT_LEVEL      (0x02U) // Drone not level: accel offsets not updated (gyro offsets are)


/****************************************************************************
GLOBAL VARIABLES
****************************************************************************/
typedef struct
{
	int16_t Gyroscope_x_raw;
	int16_t Gyroscope_y_raw;
	int16_t Gyroscope_z_raw;
	int16_t Accelerom_x_raw;
	int16_t Accelerom_y_raw;
	int16_t Accelerom_z_raw;
} IMU_raw_t;

extern IMU_raw_t IMU_raw;

typedef struct
{
	float Gyroscope_x_radps;
	float Gyroscope_y_radps;
	float Gyroscope_z_radps;
	float Accelerom_x_mps2;
	float Accelerom_y_mps2;
	float Accelerom_z_mps2;
} IMU_data_conv_t;

extern IMU_data_conv_t IMU_converted;


/****************************************************************************
FUNCTIONS PROTOTYPES
****************************************************************************/


/* IMU Init function */
void LSM6DSR_IMU_Init(void);

/* IMU periodic task */
void LSM6DSR_IMU_Task(IMU_raw_t *pIMU_raw);

/* IMU start-up calibration (gyro bias + accel level offsets). Blocking, ~1.8s */
uint8_t LSM6DSR_IMU_Calibrate(void);


void IMU_Data_Conversion(const IMU_raw_t *pIMU_raw, IMU_data_conv_t *pIMU_converted); // "inline" keyword kept only in .c file, since compilation uses "-std=gnu11", and consequently the C99/C11 inline rules apply


#endif /* DEVICES_LSM6DSR_ACCEL_IMU_INC_LSM6DSR_H_ */

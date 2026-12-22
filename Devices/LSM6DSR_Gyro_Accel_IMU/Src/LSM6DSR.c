/*
 * LSM6DSL.c
 *
 *  Created on: 12 mar 2026
 *      Author: marco91
 */


#include "LSM6DSR.h"
#include <math.h>


/****************************************************************************
GLOBAL VARIABLES
****************************************************************************/
IMU_raw_t IMU_raw = {0};
IMU_data_conv_t IMU_converted = {0};

/* Calibration offsets in raw LSB [X, Y, Z]. Float because the average of many samples has sub-LSB resolution.
   Subtracted in IMU_Data_Conversion(). Zero until LSM6DSR_IMU_Calibrate() succeeds */
static float Gyro_Offset_LSB[3]  = {0.0f, 0.0f, 0.0f};
static float Accel_Offset_LSB[3] = {0.0f, 0.0f, 0.0f};




void LSM6DSR_IMU_Init()
{
	/* Set CS to HIGH (idle) before starting any SPI transaction */
	LSM6DSR_CS_HIGH();
	/* Small delay to be sure all pins are now really high */
	Delay_ms(1.0f);

	LSM6DSR_CS_LOW(); // Set Control Select pin high to start a transaction
	SPI2_FlushRX(); // Flush previously used/written Rx buffer
	SPI2_Write(CTRL1_XL, CTRL1_XL_VAL); // Configure register CTRL1_XL
	LSM6DSR_CS_HIGH(); // Set Control Select pin low to finish a transaction

	LSM6DSR_CS_LOW(); // Set Control Select pin high to start a transaction
	SPI2_FlushRX(); // Flush previously used/written Rx buffer
	SPI2_Write(CTRL2_G, CTRL2_G_VAL); // Configure register CTRL2_G
	LSM6DSR_CS_HIGH(); // Set Control Select pin low to finish a transaction

	LSM6DSR_CS_LOW(); // Set Control Select pin high to start a transaction
	SPI2_FlushRX(); // Flush previously used/written Rx buffer
	SPI2_Write(CTRL3_C, CTRL3_C_VAL); // Configure register CTRL3_C
	LSM6DSR_CS_HIGH(); // Set Control Select pin low to finish a transaction

	LSM6DSR_CS_LOW(); // Set Control Select pin high to start a transaction
	SPI2_FlushRX(); // Flush previously used/written Rx buffer
	SPI2_Write(CTRL4_C, CTRL4_C_VAL); // Configure register CTRL4_C
	LSM6DSR_CS_HIGH(); // Set Control Select pin low to finish a transaction

	LSM6DSR_CS_LOW(); // Set Control Select pin high to start a transaction
	SPI2_FlushRX(); // Flush previously used/written Rx buffer
	SPI2_Write(CTRL8_XL, CTRL8_XL_VAL); // Configure register CTRL8_XL
	LSM6DSR_CS_HIGH(); // Set Control Select pin low to finish a transaction
}


void LSM6DSR_IMU_Task(IMU_raw_t *pIMU_raw)
{
	uint8_t IMU_Val[12];


	LSM6DSR_CS_LOW(); // Set Control Select pin low to start a transaction

	SPI2_FlushRX(); // Flush previously used/written Rx buffer

	/* Multi-byte read (auto-increment) feature */
	SPI2_Transmit((uint8_t)GYRO_OUTX_L_G | SPI_Read_Operation); // Write first address to start afterwards a burst read. Read operation will be performed in burst mode.
	SPI2_Receive((uint8_t)1U);  // Dummy read operation (discarded) to empty RX buffer. The first command only sends register address, we can ignore the Rx since it does not return valid sensor data.

	for(uint8_t i=0; i<12; i++)
	{
		SPI2_Transmit((uint8_t)Dummy_Write); // Dummy write operation for generating clock
		IMU_Val[i] = SPI2_Receive((uint8_t)0U); // Store next bytes
	}

	while(SPI2_SR & (1 << SPI_SR_BSY_OFFSET));

	LSM6DSR_CS_HIGH(); // Set Control Select pin high to finish a transaction

	pIMU_raw->Gyroscope_x_raw = (IMU_Val[1]  << 8) | IMU_Val[0];
	pIMU_raw->Gyroscope_y_raw = (IMU_Val[3]  << 8) | IMU_Val[2];
	pIMU_raw->Gyroscope_z_raw = (IMU_Val[5]  << 8) | IMU_Val[4];
	pIMU_raw->Accelerom_x_raw = (IMU_Val[7]  << 8) | IMU_Val[6];
	pIMU_raw->Accelerom_y_raw = (IMU_Val[9]  << 8) | IMU_Val[8];
	pIMU_raw->Accelerom_z_raw = (IMU_Val[11] << 8) | IMU_Val[10];
	(void)pIMU_raw->Gyroscope_x_raw; // only for debug purposes to set breakpoint here
	/* Keep result currently in "raw form". Convert to float only when needed, to reduce CPU load */
}


/* Measures gyro bias and accel offsets at start-up. The drone must stand still on a level surface.
   - Gyro:  at rest the true rate is 0, so the average reading is the bias.
   - Accel: at rest and level the true values are X=0, Y=0, Z=+-1g, so the difference is the offset.
            This also removes a small mounting tilt of the sensor (the "level" reference becomes the drone's frame).
   Blocking, ~1.8s. Call it after LSM6DSR_IMU_Init() and before the main loop.
   Returns IMU_CALIB_OK, or a bit mask of IMU_CALIB_ERR_x (offsets that failed keep their previous value). */
uint8_t LSM6DSR_IMU_Calibrate(void)
{
	IMU_raw_t Sample;
	int16_t   Gyro[3];
	int16_t   Gyro_Min[3] = {INT16_MAX, INT16_MAX, INT16_MAX};
	int16_t   Gyro_Max[3] = {INT16_MIN, INT16_MIN, INT16_MIN};
	float     Sum_Gyro[3]  = {0.0f, 0.0f, 0.0f};
	float     Sum_Accel[3] = {0.0f, 0.0f, 0.0f};
	float     Avg_Accel[3];
	float     One_g_Z;
	uint8_t   Result = IMU_CALIB_OK;
	uint32_t  i;
	uint32_t  k;

	/* Let the sensor's output and internal filters settle after init */
	Delay_ms(IMU_CALIB_SETTLE_MS);

	for (i = 0U; i < IMU_CALIB_SAMPLES; i++)
	{
		Delay_ms(IMU_CALIB_SAMPLE_PERIOD_MS);
		LSM6DSR_IMU_Task(&Sample);

		Gyro[0] = Sample.Gyroscope_x_raw;
		Gyro[1] = Sample.Gyroscope_y_raw;
		Gyro[2] = Sample.Gyroscope_z_raw;

		for (k = 0U; k < 3U; k++)
		{
			Sum_Gyro[k] += (float)Gyro[k];
			if (Gyro[k] < Gyro_Min[k]) Gyro_Min[k] = Gyro[k];
			if (Gyro[k] > Gyro_Max[k]) Gyro_Max[k] = Gyro[k];
		}

		Sum_Accel[0] += (float)Sample.Accelerom_x_raw;
		Sum_Accel[1] += (float)Sample.Accelerom_y_raw;
		Sum_Accel[2] += (float)Sample.Accelerom_z_raw;
	}

	/* Motion check: if the gyro readings varied too much, the drone was moved -> averages are not a valid bias */
	for (k = 0U; k < 3U; k++)
	{
		if ((Gyro_Max[k] - Gyro_Min[k]) > GYRO_CALIB_MAX_SPREAD_LSB)
		{
			return IMU_CALIB_ERR_MOVED;
		}
	}

	/* Gyro bias */
	for (k = 0U; k < 3U; k++)
	{
		Gyro_Offset_LSB[k] = Sum_Gyro[k] / (float)IMU_CALIB_SAMPLES;
	}

	/* Accel level offsets */
	for (k = 0U; k < 3U; k++)
	{
		Avg_Accel[k] = Sum_Accel[k] / (float)IMU_CALIB_SAMPLES;
	}

	/* Z reads +1g with the sensor facing up, -1g if mounted upside down: keep the measured sign */
	One_g_Z = (Avg_Accel[2] >= 0.0f) ? ACCEL_1G_LSB : -ACCEL_1G_LSB;

	/* Level check: a tilted drone would store its tilt as "level" */
	if ((fabsf(Avg_Accel[0]) > ACCEL_CALIB_MAX_TILT_LSB) ||
	    (fabsf(Avg_Accel[1]) > ACCEL_CALIB_MAX_TILT_LSB) ||
	    (fabsf(fabsf(Avg_Accel[2]) - ACCEL_1G_LSB) > ACCEL_CALIB_1G_TOL_LSB))
	{
		Result |= IMU_CALIB_ERR_NOT_LEVEL;
	}
	else
	{
		Accel_Offset_LSB[0] = Avg_Accel[0];
		Accel_Offset_LSB[1] = Avg_Accel[1];
		Accel_Offset_LSB[2] = Avg_Accel[2] - One_g_Z;
	}

	return Result;
}


inline void IMU_Data_Conversion(const IMU_raw_t *pIMU_raw, IMU_data_conv_t *pIMU_converted)
{
	/* Remove calibration offsets, then convert raw gyroscope and accelerometer data to actual data with unit format */
	pIMU_converted->Gyroscope_x_radps = (((float)pIMU_raw->Gyroscope_x_raw - Gyro_Offset_LSB[0]) * GYRO_SENSITIVITY); // access it by-reference (equivalent to writing '*' for a variable): to update output parameter
	pIMU_converted->Gyroscope_y_radps = (((float)pIMU_raw->Gyroscope_y_raw - Gyro_Offset_LSB[1]) * GYRO_SENSITIVITY);
	pIMU_converted->Gyroscope_z_radps = (((float)pIMU_raw->Gyroscope_z_raw - Gyro_Offset_LSB[2]) * GYRO_SENSITIVITY);
	pIMU_converted->Accelerom_x_mps2  = (((float)pIMU_raw->Accelerom_x_raw - Accel_Offset_LSB[0]) * ACCEL_SENSITIVITY);
	pIMU_converted->Accelerom_y_mps2  = (((float)pIMU_raw->Accelerom_y_raw - Accel_Offset_LSB[1]) * ACCEL_SENSITIVITY);
	pIMU_converted->Accelerom_z_mps2  = (((float)pIMU_raw->Accelerom_z_raw - Accel_Offset_LSB[2]) * ACCEL_SENSITIVITY);
}

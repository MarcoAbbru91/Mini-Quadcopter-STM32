/*
 * LIS2MDL.c
 *
 *  Created on: Jul 30, 2026
 *      Author: marco91
 */


#include "LIS2MDL.h"
#include "Timer.h"



/****************************************************************************
GLOBAL VARIABLES
****************************************************************************/
Magnetom_raw_t Magnetom_raw = {0};
Magnetom_data_conv_t Magnetom_Gauss = {0};

/* Hard-iron offsets in raw LSB [X, Y, Z], written into the sensor's OFFSET_x_REG registers (the sensor subtracts them from its output).
   Start from the stored constants; LIS2MDL_Magnetom_Calibrate() overwrites them */
static volatile int16_t Mag_Offset_LSB[3] = {MAG_HARD_IRON_X_LSB, MAG_HARD_IRON_Y_LSB, MAG_HARD_IRON_Z_LSB};




/* Writes the hard-iron offsets into the sensor's registers (16-bit two's complement, same LSB as the output registers) */
static uint8_t LIS2MDL_Write_HardIron(int16_t Offset_x, int16_t Offset_y, int16_t Offset_z)
{
	uint8_t retVal;

	retVal  = I2C_Write(LIS2MDL_I2C_ADDR, OFFSET_X_REG_L, (uint8_t)((uint16_t)Offset_x & 0xFFU));
	retVal |= I2C_Write(LIS2MDL_I2C_ADDR, OFFSET_X_REG_H, (uint8_t)((uint16_t)Offset_x >> 8));
	retVal |= I2C_Write(LIS2MDL_I2C_ADDR, OFFSET_Y_REG_L, (uint8_t)((uint16_t)Offset_y & 0xFFU));
	retVal |= I2C_Write(LIS2MDL_I2C_ADDR, OFFSET_Y_REG_H, (uint8_t)((uint16_t)Offset_y >> 8));
	retVal |= I2C_Write(LIS2MDL_I2C_ADDR, OFFSET_Z_REG_L, (uint8_t)((uint16_t)Offset_z & 0xFFU));
	retVal |= I2C_Write(LIS2MDL_I2C_ADDR, OFFSET_Z_REG_H, (uint8_t)((uint16_t)Offset_z >> 8));

	return (retVal);
}


uint8_t LIS2MDL_Magnetom_Init()
{
	uint8_t retVal = I2C_ERROR; // I2C, differently from SPI, has several "buil-in" error status in its protocol

	retVal  = I2C_Write(LIS2MDL_I2C_ADDR, CFG_REG_A, CFG_REG_A_VAL); // Configure register REGA
	retVal |= I2C_Write(LIS2MDL_I2C_ADDR, CFG_REG_B, CFG_REG_B_VAL); // Configure register REGB
	retVal |= I2C_Write(LIS2MDL_I2C_ADDR, CFG_REG_C, CFG_REG_C_VAL); // Configure register REGC
	retVal |= LIS2MDL_Write_HardIron(Mag_Offset_LSB[0], Mag_Offset_LSB[1], Mag_Offset_LSB[2]); // Hard-iron registers are reset at power-off, so write them at every start-up

	return (retVal);
}


void LIS2MDL_Magnetom_Task(Magnetom_raw_t *pMagnetom_raw)
{
	uint8_t retVal = I2C_ERROR;
	uint8_t Magnetic_Val[NUM_OUTPUT_REG];


	/* Burst read of magnetometer output registers */
	retVal = I2C_ReadBurst(LIS2MDL_I2C_ADDR, OUTX_L_REG, Magnetic_Val, NUM_OUTPUT_REG); // Read first byte of the 6-bytes representing the magnetic value. Burst read will be started from here
  //retVal = I2C_Read(LIS2MDL_I2C_ADDR, OUTX_H_REG, &Magnetic_Val); // Read second byte of the 6-bytes representing the magnetic value
  //retVal = I2C_Read(LIS2MDL_I2C_ADDR, OUTY_L_REG, &Magnetic_Val); // Read third byte of the 6-bytes representing the magnetic value
  //retVal = I2C_Read(LIS2MDL_I2C_ADDR, OUTY_H_REG, &Magnetic_Val); // Read fourth byte of the 6-bytes representing the magnetic value
  //retVal = I2C_Read(LIS2MDL_I2C_ADDR, OUTZ_L_REG, &Magnetic_Val); // Read fifth byte of the 6-bytes representing the magnetic value
  //retVal = I2C_Read(LIS2MDL_I2C_ADDR, OUTZ_H_REG, &Magnetic_Val); // Read sixth byte of the 6-bytes representing the magnetic value
	if(retVal != I2C_OK)
	{
		// Keep the previous valid sample instead of using garbage
	}
	else
	{
		pMagnetom_raw->Magnetic_x_raw = (Magnetic_Val[1] << 8) | Magnetic_Val[0];
		pMagnetom_raw->Magnetic_y_raw = (Magnetic_Val[3] << 8) | Magnetic_Val[2];
		pMagnetom_raw->Magnetic_z_raw = (Magnetic_Val[5] << 8) | Magnetic_Val[4];
	}

	//float Magnetom_x_Gauss = mx_raw * MAGNETIC_SENSITIVITY; // Keep result currently in "raw form". Convert to float only when needed to reduce CPU load
	//float Magnetom_y_Gauss = my_raw * MAGNETIC_SENSITIVITY; // Keep result currently in "raw form". Convert to float only when needed to reduce CPU load
	//float Magnetom_z_Gauss = mz_raw * MAGNETIC_SENSITIVITY; // Keep result currently in "raw form". Convert to float only when needed to reduce CPU load
}

/* Hard-iron calibration: rotate the drone slowly in all directions (roll, pitch and yaw, full turns) while it runs.
   Magnets fixed to the drone add a constant offset to each axis, so the readings of a full rotation describe
   a sphere whose centre is shifted: centre = (max + min) / 2 per axis = offset to subtract.
   The new offsets are written into the sensor, and kept in Mag_Offset_LSB[] to be copied into MAG_HARD_IRON_x_LSB.
   Blocking, ~20s. Returns MAG_CALIB_OK, or a MAG_CALIB_ERR_x value. */
uint8_t LIS2MDL_Magnetom_Calibrate(void)
{
	Magnetom_raw_t Sample = {0};
	int16_t  Mag[3];
	int16_t  Mag_Min[3];
	int16_t  Mag_Max[3];
	uint32_t i;
	uint32_t k;

	/* Clear the hard-iron registers: the calibration needs uncorrected data */
	if (LIS2MDL_Write_HardIron(0, 0, 0) != I2C_OK)
	{
		return MAG_CALIB_ERR_I2C;
	}
	Delay_ms(MAG_CALIB_SAMPLE_PERIOD_MS); // Skip the sample which may still contain the old offsets

	/* First sample initializes min/max (avoids including the {0} init value if the first I2C read fails) */
	Delay_ms(MAG_CALIB_SAMPLE_PERIOD_MS);
	LIS2MDL_Magnetom_Task(&Sample);
	Mag_Min[0] = Mag_Max[0] = Sample.Magnetic_x_raw;
	Mag_Min[1] = Mag_Max[1] = Sample.Magnetic_y_raw;
	Mag_Min[2] = Mag_Max[2] = Sample.Magnetic_z_raw;

	for (i = 0U; i < MAG_CALIB_SAMPLES; i++)
	{
		Delay_ms(MAG_CALIB_SAMPLE_PERIOD_MS);
		LIS2MDL_Magnetom_Task(&Sample); // On I2C error the previous sample is kept: harmless for min/max

		Mag[0] = Sample.Magnetic_x_raw;
		Mag[1] = Sample.Magnetic_y_raw;
		Mag[2] = Sample.Magnetic_z_raw;

		for (k = 0U; k < 3U; k++)
		{
			if (Mag[k] < Mag_Min[k]) Mag_Min[k] = Mag[k];
			if (Mag[k] > Mag_Max[k]) Mag_Max[k] = Mag[k];
		}
	}

	/* Every axis must have pointed both "towards" and "away from" the Earth's field */
	for (k = 0U; k < 3U; k++)
	{
		if ((Mag_Max[k] - Mag_Min[k]) < MAG_CALIB_MIN_SPAN_LSB)
		{
			/* Restore the previous offsets */
			(void)LIS2MDL_Write_HardIron(Mag_Offset_LSB[0], Mag_Offset_LSB[1], Mag_Offset_LSB[2]);
			return MAG_CALIB_ERR_NOT_ROTATED;
		}
	}

	for (k = 0U; k < 3U; k++)
	{
		Mag_Offset_LSB[k] = (int16_t)(((int32_t)Mag_Max[k] + (int32_t)Mag_Min[k]) / 2);
	}

	if (LIS2MDL_Write_HardIron(Mag_Offset_LSB[0], Mag_Offset_LSB[1], Mag_Offset_LSB[2]) != I2C_OK)
	{
		return MAG_CALIB_ERR_I2C;
	}

	return MAG_CALIB_OK;
}


void LIS2MDL_Data_Conversion(const Magnetom_raw_t *pMagnetom_raw, Magnetom_data_conv_t *pMagnetom_Gauss)
{
	/* Convert to Gauss. Hard-iron offsets are already subtracted by the sensor (OFFSET_x_REG registers) */
	pMagnetom_Gauss->Magnetic_x_Gauss = (float)pMagnetom_raw->Magnetic_x_raw * MAGNETIC_SENSITIVITY;
	pMagnetom_Gauss->Magnetic_y_Gauss = (float)pMagnetom_raw->Magnetic_y_raw * MAGNETIC_SENSITIVITY;
	pMagnetom_Gauss->Magnetic_z_Gauss = (float)pMagnetom_raw->Magnetic_z_raw * MAGNETIC_SENSITIVITY;
}

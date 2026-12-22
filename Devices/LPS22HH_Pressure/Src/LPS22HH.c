/*
 * LPS22HH.c
 *
 *  Created on: Mar 10, 2026
 *      Author: marco91
 */


#include "LPS22HH.h"


/****************************************************************************
DEFINES
****************************************************************************/
/* Ground-pressure (p0) calibration */
#define P0_SETTLE_SAMPLES   10U      // Samples discarded while the sensor's low-pass filter settles (10 x 20ms = 200ms)
#define P0_AVG_SAMPLES      50U      // Samples averaged for p0 (50 x 20ms = 1s)
#define P0_SAMPLE_PERIOD_MS 20.0f    // LPS22HH ODR = 50Hz -> a new sample every 20ms
#define P0_MIN_VALID_HPA    800.0f   // Plausibility range: outside it the sensor reading is considered faulty
#define P0_MAX_VALID_HPA    1100.0f


/****************************************************************************
GLOBAL VARIABLES
****************************************************************************/
uint32_t Pressure_raw = 0UL;
float Pressure_hPa = 0.0f;

float p0_hPa = P0_DEFAULT_HPA; // Ground reference pressure: altitude is 0m where the drone was powered on





void LPS22HH_Pressure_Init()
{
	/* Set CS to HIGH (idle) before starting any SPI transaction */
	LPS22HH_CS_HIGH();
	/* Small delay to be sure all pins are now really high */
	Delay_ms(1.0f);

	LPS22HH_CS_LOW(); // Set Control Select pin high to start a transaction
	SPI2_FlushRX(); // Flush previously used/written Rx buffer
	SPI2_Write(CTRL_REG1, CTRL_REG1_VAL); // Configure register REG1
	LPS22HH_CS_HIGH(); // Set Control Select pin low to finish a transaction

	LPS22HH_CS_LOW(); // Set Control Select pin high to start a transaction
	SPI2_FlushRX(); // Flush previously used/written Rx buffer
	SPI2_Write(CTRL_REG2, CTRL_REG2_VAL); // Configure register REG2
	LPS22HH_CS_HIGH(); // Set Control Select pin low to finish a transaction

	LPS22HH_CS_LOW(); // Set Control Select pin high to start a transaction
	SPI2_FlushRX(); // Flush previously used/written Rx buffer
	SPI2_Write(CTRL_REG3, CTRL_REG3_VAL); // Configure register REG3
	LPS22HH_CS_HIGH(); // Set Control Select pin low to finish a transaction

	LPS22HH_CS_LOW(); // Set Control Select pin high to start a transaction
	SPI2_FlushRX(); // Flush previously used/written Rx buffer
	SPI2_Write(FIFO_CTRL, FIFO_CTRL_VAL); // Configure FIFO register
	LPS22HH_CS_HIGH(); // Set Control Select pin low to finish a transaction
}

/* Measures the ground pressure at start-up (drone must be standing still).
   Blocking, ~1.2s. Call it after LPS22HH_Pressure_Init() and before the main loop.
   Returns 0 on success, 1 if the readings were implausible (p0 stays at P0_DEFAULT_HPA). */
uint8_t Calibrate_Ground_Pressure(void)
{
	uint32_t Pressure_raw_local;
	float    Pressure_hPa_local;
	float    Sum_hPa = 0.0f;
	float    Avg_hPa;
	uint32_t i;

	/* Discard first samples: the sensor's internal low-pass filter needs time to settle after init */
	for (i = 0U; i < P0_SETTLE_SAMPLES; i++)
	{
		Delay_ms(P0_SAMPLE_PERIOD_MS);
		LPS22HH_Pressure_Task(&Pressure_raw_local);
	}

	/* Average the following samples */
	for (i = 0U; i < P0_AVG_SAMPLES; i++)
	{
		Delay_ms(P0_SAMPLE_PERIOD_MS);
		LPS22HH_Pressure_Task(&Pressure_raw_local);
		LPS22HH_Data_Conversion(&Pressure_raw_local, &Pressure_hPa_local);
		Sum_hPa += Pressure_hPa_local;
	}

	Avg_hPa = Sum_hPa / (float)P0_AVG_SAMPLES;

	/* Plausibility check: protects against a faulty/unconnected sensor (e.g. reading 0 -> division by zero in the altitude formula) */
	if ((Avg_hPa < P0_MIN_VALID_HPA) || (Avg_hPa > P0_MAX_VALID_HPA))
	{
		return 1U;
	}

	p0_hPa = Avg_hPa;
	return 0U;
}

void LPS22HH_Pressure_Task(uint32_t *pPressure_raw)
{
	uint8_t Pressure_Val[3];

	//***** Apparently the read burst operation is not working well for this sensor (at least with SPI Mode 3 configuration - CPHA & CPOL). *****//
	//*****	For this reason currently this basic read operation is performed. However, since it is executed every 50ms it does not create problems to the scheduler. *****//

	LPS22HH_CS_LOW();
	SPI2_FlushRX();
	Pressure_Val[0] = SPI2_Read(PRESSURE_OUT_XL);
	LPS22HH_CS_HIGH();

	LPS22HH_CS_LOW();
	SPI2_FlushRX();
	Pressure_Val[1] = SPI2_Read(PRESSURE_OUT_L);
	LPS22HH_CS_HIGH();

	LPS22HH_CS_LOW();
	SPI2_FlushRX();
	Pressure_Val[2] = SPI2_Read(PRESSURE_OUT_H);
	LPS22HH_CS_HIGH();

	*pPressure_raw = (uint32_t)Pressure_Val[2]<<16 | (uint32_t)Pressure_Val[1]<<8 | (uint32_t)Pressure_Val[0];
	(void)pPressure_raw; // only for debug purposes to set breakpoint here
	/* Keep result currently in "raw form". Convert to float only when needed, to reduce CPU load */
}


inline void LPS22HH_Data_Conversion(const uint32_t *pPressure_raw, float *pPressure_hPa)
{
	/* Convert raw pressure value into ......   measurement unit */
	*pPressure_hPa = ((float)*pPressure_raw / PRESSURE_SENSITIVITY); // By-reference update of output parameter
}

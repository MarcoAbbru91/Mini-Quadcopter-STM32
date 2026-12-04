/*  Cortex-M4 core intrinsics for interrupt masking (PRIMASK) */
 
/* IMPORTANT: this project was built until September using an older version of STM32CubeIDE,
   which was running a GCC "arm-none-eabi-gcc" version <= 13.x. With that version, a call
   to an undeclared function was only a warning (-Wimplicit-function-declaration).
   By using now a newer version of STM32CubeIDE, running "arm-none-eabi-gcc" version 14.x,
   the "undeclared function" is "promoted" from warning to error. For this reason, the project
   build started failing without any change to the sources.
   This new file is therefore created since the below functions are now required (and need to be
   include) by some BLE files. */

#ifndef CORTEX_INTRINSICS_H_
#define CORTEX_INTRINSICS_H_


#include <stdint.h>


/****************************************************************************
FUNCTIONS
****************************************************************************/

/* CMSIS-equivalent intrinsics, required by the BlueNRG middleware (ble_list.c, etc),
 * since in this project the CMSIS device headers from STM are not included */

/* Read the PRIMASK register (bit 0 set = all maskable interrupts disabled) */
__attribute__((always_inline)) static inline uint32_t __get_PRIMASK(void) // Implemented as static inline, like real CMSIS, so there is no call overhead
{
	uint32_t primask;
	__asm volatile ("MRS %0, primask" : "=r" (primask) : : "memory");
	return primask;
}

/* Write the PRIMASK register, typically to restore a previously saved value */
__attribute__((always_inline)) static inline void __set_PRIMASK(uint32_t primask) // Implemented as static inline, like real CMSIS, so there is no call overhead
{
	__asm volatile ("MSR primask, %0" : : "r" (primask) : "memory");
}

/* Enable all maskable interrupts by clearing the PRIMASK bit */
__attribute__((always_inline)) static inline void __enable_irq(void) // Implemented as static inline, like real CMSIS, so there is no call overhead
{
	__asm volatile ("cpsie i" : : : "memory");
}

/* Disable all maskable interrupts by setting the PRIMASK bit */
__attribute__((always_inline)) static inline void __disable_irq(void) // Implemented as static inline, like real CMSIS, so there is no call overhead
{
	__asm volatile ("cpsid i" : : : "memory");
}


#endif /* CORTEX_INTRINSICS_H_ */

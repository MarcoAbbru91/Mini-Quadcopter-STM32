# Mini-quadcopter with STM32
Mini quadcopter with STM32 microcontroller, featuring bare-metal firmware in C-code (no libraries, no CMSIS or HAL from STM32 - only direct register programming) and control algorithm developed with Matlab/Simulink.

🚧 Project Status: Final testing on real drone HW <br />
(The project was temporarily paused for around 3 months due to the birth of my second child)

Pushed on main branch
- [x] Initial implementation of:
      1. Clock and Reset (RCC) (HSI Clock)
      2. General-Purpose Timer (1 Channel on TIM4)
      3. PWM control on TIM4 channel
      4. SPI driver
      5. GPIOs
- [x] Clock source as PLL at 84 MHz.
- [x] SysTick implementation. Extend implementation for TIM4 and PWM (for remaining 3 channels).
- [x] Pressure, Magnetic and Accelerometer/IMU sensors firmware implementation (with related SPI and GPIO configuration).
- [X] PWM update/optimization (variable frequency PWM and switched to center-aligned)
- [X] SPI code improvement after full testing of reading sensors' data
- [X] BLE module integration
- [X] Controller implementation and tuning (PIDs, AHRS filter and Kalman filter) in Simulink
- [X] Addition of magnetometer sensors in the system, together with its I2C driver
- [X] Complete integration of firmware and control algorithm (Simulink generated code)

In Progress
- [ ] Final testing on real drone HW (bugfixing/improvements)
- [ ] Custom makefile (indipendent from STM32CubeIDE internal makefile)

Upcoming / In pipeline
- [ ] HAL layer improvement and firmware code cleanup
- [ ] DMA configuration

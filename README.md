# STM32F446RE DHT11 Sensor Interface with Bluetooth

This project involves interfacing a DHT11 temperature and humidity sensor with the STM32F446RE Nucleo board and transmitting the readings wirelessly using an HC-05 Bluetooth module.

I developed the code in Embedded C using STM32CubeIDE without using STM32 HAL or any existing DHT11 libraries. I used direct register programming and referred to the DHT11 datasheet and STM32 reference manual while developing the code.

The DHT11 uses a custom single-wire communication protocol. The STM32 initiates communication by pulling the data line LOW for approximately 20 ms. The sensor then responds by transmitting 40 bits of data. I used TIM2 to generate the required delays and TIM3 input capture to measure the pulse widths. The duration of each HIGH pulse is used to distinguish between logic 0 and logic 1 and reconstruct the received data.

I also implemented a custom UART transmitter using USART1 to communicate with the HC-05 module. The received temperature and humidity values are converted into ASCII characters and transmitted as readable text to a Bluetooth serial terminal on my phone.

A Logic Analyzer was used to observe the communication waveform and verify the pulse timings. I also used STM32CubeProgrammer and the ST-LINK debugger to inspect the received data in MCU memory during debugging.

The sensor reading and Bluetooth transmission are currently working. The present version reads the sensor once and repeatedly transmits the acquired values. Continuous sensor acquisition is a planned improvement.

Hardware: STM32F446RE, DHT11, HC-05 Bluetooth module.

Tools: STM32CubeIDE, Embedded C, Logic Analyzer and STM32CubeProgrammer.

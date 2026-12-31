# STM32_BMP280_I2C_SPI
## Pin Configuration 
       b6-scl,b7-sda --BMP280
       a9-rx,a10-tx  --UART
       Later, I will connect the OLED display to display sensor readings using the I2C communication protocol.
# Main points while programming BMP280 Sensor I2C protocol.
       Find the address of the sensor and right-shift the address to make read(1) or write(0).
       Then set the control message 0xF4 register to data acquisition before reading data from registers.
       Find the address of the temperature register and read values from 3 registers 0xFA,temperature_data[3].
       Find the address of the pressure registers and read values from 3 registers 0xF7,pressure_data[3].
       adc_T and adc_p variables will be the sensor's real-time data; they will be sent in hexadecimal.
       Check the calibration code in the datasheet and memory map; there you can find all.
       Read the calibration values from the registers of the LSB and MSB of 8+8 16 bits from temperature dig_T1-T3,dig_P1-P9.
       Check the calibration values after checking the sensor and usart ttl is connected.
       Calibration values will be read at the start of the code before the while loop and then used in the compensation code which is given in the datasheet.
       Then do the math with the adc_t,adc_p in the calibration program to get the Q24.8 values
       Use those  Q24.8 values in the formulas temperature/100,p_pa = (uint32_t)(p >> 8),p_pa / 100,to get the required outputs.
       If you want altitude, use the p_pa value for that.
       Always check whether the variables you need to use are signed or unsigned, and check you use the 32 bits and pressure you use the 64 bits, which is clearly mentioned in the datasheet.
       I will improve the code by writing it in a much simpler way to decrease the flash storage.
       
       
       

       



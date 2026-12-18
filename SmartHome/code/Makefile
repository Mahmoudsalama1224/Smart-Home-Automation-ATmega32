MCU = atmega32
F_CPU = 16000000UL
TARGET = SMART_HOME
SRC = main.c APP/app.c $(wildcard HAL/*/*.c) $(wildcard MCAL/*/*.c)

all:
	avr-gcc -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -std=gnu99 -funsigned-char $(SRC) -o $(TARGET).elf
	avr-objcopy -R .eeprom -O ihex $(TARGET).elf $(TARGET).hex
	avr-size --mcu=$(MCU) --format=avr $(TARGET).elf

clean:
	rm -f $(TARGET).elf $(TARGET).hex

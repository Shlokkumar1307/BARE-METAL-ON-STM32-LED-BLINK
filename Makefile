CC 	=arm-none-eabi-gcc
OBJCOPY 	=arm-none-eabi-objcopy
SIZE	= arm-none-eabi-size


CFLAGS	= -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard \
          -O0 -g -Wall -ffreestanding -nostdlib

LDFLAGS	= -T linker/linker.ld -nostdlib

SRCS	= startup/startup.c main.c
TARGET 	= firmware

all:
	$(CC) $(CFLAGS) $(LDFLAGS) $(SRCS) -o $(TARGET).elf
	$(OBJCOPY) -O binary $(TARGET).elf $(TARGET).bin
	$(SIZE) $(TARGET).elf

flash:
	st-flash write $(TARGET).bin 0x08000000

clean:
	rm -f $(TARGET).elf $(TARGET).bin


CC = arm-none-eabi-gcc
AS = arm-none-eabi-as
LD = arm-none-eabi-ld
OBJCOPY = arm-none-eabi-objcopy
SIZE = arm-none-eabi-size

TARGET = firmware

CFLAGS = -mcpu=cortex-m7 -mthumb -O2 -g -Wall
CFLAGS += -ffunction-sections -fdata-sections
LDFLAGS = -T linker.ld -nostdlib --gc-sections

OBJS = head.o main.o

all: $(TARGET).elf $(TARGET).bin

head.o: head.s
	$(AS) -mcpu=cortex-m7 -mthumb -g -o head.o head.s

main.o: main.c
	$(CC) $(CFLAGS) -c -o main.o main.c

$(TARGET).elf: $(OBJS)
	$(LD) $(LDFLAGS) -o firmware.elf head.o main.o
	$(SIZE) firmware.elf

$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary firmware.elf firmware.bin

flash: $(TARGET).elf
	openocd -f openocd.cfg -c "program firmware.elf verify reset exit"

clean:
	rm -f *.o $(TARGET).elf $(TARGET).bin

.PHONY: all flash clean

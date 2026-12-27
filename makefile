CC = arm-none-eabi-gcc
DEBUGGER = arm-none-eabi-gdb

CPUFLAGS = -mcpu=cortex-m3 -mthumb -mfloat-abi=soft
WFLAGS = -Wall -Wextra
IFLAGS = -I include -I CMSIS/cmsis-device-f1/Include -I CMSIS/cmsis-core/Include
DFLAGS = -D STM32F103xB
.PHONY = build program

program:
	$(DEBUGGER) bin/firmware.elf -batch -q \
	-ex "target remote localhost:3333" \
	-ex "monitor reset init" \
	-ex "monitor flash write_image erase bin/firmware.elf" \
	-ex "monitor resume" 

build: bin/firmware.elf

bin/firmware.elf: obj/startup.o obj/main.o obj/hardware.o obj/wires.o obj/interface.o obj/cable_test_routines.o linker.ld | bin
	$(CC) obj/startup.o obj/main.o obj/wires.o obj/hardware.o obj/interface.o obj/cable_test_routines.o \
	-T linker.ld -nostartfiles \
	$(CPUFLAGS) \
	$(WFLAGS) \
	$(IFLAGS) \
	$(DFLAGS) \
	-o bin/firmware.elf

# Compiling the startup file
obj/startup.o: startup.c | obj
	$(CC) -c startup.c \
	$(CPUFLAGS) \
	$(WFLAGS) \
	$(IFLAGS) \
	$(DFLAGS) \
	-o $@


# Pattern rule for compiling all the source files in src/
obj/%.o: src/%.c | obj
	$(CC) -c $(CPUFLAGS) \
	$(WFLAGS) \
	$(IFLAGS) \
	$(DFLAGS) \
	$< \
	-o $@
	
# Creating bin and obj directories
obj:
	mkdir -p obj

bin:
	mkdir -p bin
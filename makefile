CC = arm-none-eabi-gcc
CPUFLAGS = -mcpu=cortex-m3 -mthumb -mfloat-abi=soft
WFLAGS = -Wall -Wextra
IFLAGS = -I include -I CMSIS/cmsis-device-f1/Include -I CMSIS/cmsis-core/Include
DFLAGS = -D STM32F103xB
.PHONY = build

build: bin/firmware.elf

bin/firmware.elf: obj/startup.o obj/main.o linker.ld | bin
	$(CC) obj/startup.o obj/main.o \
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
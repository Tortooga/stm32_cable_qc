CC = arm-none-eabi-gcc
CPUFLAGS = -mcpu=cortex-m3 -mthumb -mfloat-abi=soft
WFLAGS = -Wall -Wextra
.PHONY = build

build: bin/firmware.elf

bin/firmware.elf: obj/startup.o obj/main.o linker.ld | bin
	$(CC) obj/startup.o obj/main.o \
	-T linker.ld -nostartfiles \
	$(CPUFLAGS) \
	-o bin/firmware.elf

# Compiling the startup file
obj/startup.o: startup.c | obj
	$(CC) -c startup.c \
	$(CPUFLAGS) \
	$(WFLAGS) \
	-o $@


# Pattern rule for compiling all the source files in src/
obj/%.o: src/%.c | obj
	$(CC) -c $(CPUFLAGS) \
	$(WFLAGS) \
	$< \
	-o $@
	
# Creating bin and obj directories
obj:
	mkdir -p obj

bin:
	mkdir -p bin
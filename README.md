# Cable Quality Control Device
This project implements a cable quality control device built around the STM32F103 MCU. The firmware performs automated cable integrity tests, identifying issues such as open circuits, short-circuits and terminal mismatches, with results communicated through an LED-based signalling interface.

The firmware is written at the register level using CMSIS, with a custom startup file, linker script and build system. The software architecture is organised into layered abstractions, ranging from low-level hardware drivers, to wire connection abstractions and cable-level operations. 

## Table of Contents
[Prototype Schematic](#prototype-schematic) \
[Signal Table](#signal-table) \
[Cable Terminals](#cable-terminals) \
[Cable Tests](#cable-tests) \
[Build and Flashing Instructions](#build-and-flashing-instructions) 

## Prototype Schematic 
![Could not load schematic.](./docs/stm32_cable_qc_schematic.svg)

## Signal Table
| Signal | STM32 Pin | Direction | Target | Description |
|---|---|---|---|---|
| `OUT_SYS_ERR` | PB12 | Output | Red LED | Indicates a system error |
| `OUT_ACK` | PB13 | Output | Green LED | Acknowledgement signal |
| `OUT_REQ` | PB14 | Output | Green LED | Request signal |
| `IN_REQ` | PB15 | Input | Pushbutton | User request input |
| `OUT_ERR_WIRE_1` | PB6 | Output | Blue LED | Error-wire index, bit 1 |
| `OUT_ERR_WIRE_0` | PB7 | Output | Blue LED | Error-wire index, bit 0 |
| `OUT_STATUS_1` | PB8 | Output | Yellow LED | Test status, bit 1 |
| `OUT_STATUS_0` | PB9 | Output | Yellow LED | Test status, bit 0 |

## Cable Terminals 
This table identifies the GPIO pin corresponding to each terminal on each wire in the cable:
| Channel | Input Terminal | Output Terminal |
|---|---|---|
| 0 | PA8 | PA3 |
| 1 | PA9 | PA2 |
| 2 | PA10 | PA1 |
| 3 | PA11 | PA0 |

## Cable Tests
After each wire terminal in the cable is connected to a GPIO pin (See [Cable Terminals](#cable-terminals)), the firmware executes the cable test routines and reports the outcome on the status leds "OUT_STATUS_0" and "OUT_STATUS_1". 

The following table identifies each cable test status, and the corresponding status led values:

| Status | Status Code | OUT_STATUS_1 | OUT_STATUS_0 | Explanation |
|---|---:|---:|---:|---|
| SUCCESS | 0 | 0 | 0 | No issues were detected during the cable test. |
| Short Circuit | 1 | 0 | 1 | Two wires are electrically coupled. |
| Gap in Circuit | 2 | 1 | 0 | The input terminal of a wire does not receive the expected signal. |
| Terminal Mismatch | 3 | 1 | 1 | An incorrect input terminal exclusively receives the signal from an output terminal. |

If the Status Code is not 0, the channel of the wire causing the issue is reported on the LEDs "OUT_ERR_WIRE_0" and "OUT_ERR_WIRE_1". Where "OUT_ERR_WIRE_0" represents the lower bit and "OUT_ERR_WIRE_1" represents the higher bit of the channels index in binary.

## Build and Flashing Instructions
I have written a custom [`makefile`](./makefile) to easily build and flash the program into your MCU. The following are the hardware and software requirements to be able to use it. If you are willing to write your own building and flashing routines, you do not need to adhere to these requirements. 

### Hardware Requirements
1. Any `STM32F103xB` MCU with pinned out GPIOA and GPIOB ports. 
2. `ST-Link/V2` programmer/debugger.

### Software Requirements
1. ARM cross-compilation toolchain (`arm-none-eabi-gcc`)
2. ARM GNU Debugger (`arm-none-eabi-gdb`)
3. Open On-Chip Debugger (`OpenOCD`)
4. GNU `make` build system.

After assembling the prototype, you can use the custom [`makefile`](./makefile) to build and flash the firmware onto the MCU.

### How to build the firmware image
To build the firmware run `make build`. The image will be located at `bin/firmware.elf`.

### How to flash the image into the MCU
First, make sure that the usb terminal connecting the `ST-Link` device is visible to the system you are using. On Ubuntu, You can do that by running `lsusb`.

Running `openocd -f openocd/stlink.cfg -f openocd/stm32f1x.cfg` will initiate an `OpenOCD` server connected to your `ST-Link` device, and configured to program your MCU. The server will be listening for `GDB` connections on port `3333`.

On a different terminal, running `make program` will establish a `GDB` connection with the OpenOCD server, then it will flash the MCU with the firmware image `bin/firmware.elf`.
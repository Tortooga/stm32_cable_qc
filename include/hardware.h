#ifndef HARDWARE_H
#define HARDWARE_H

#include <stdint.h>
#include <stdbool.h>

#include "stm32f1xx.h"

/*
    These are the relevent pin states.
    PIN_CONF_OUT is always at 2MHz.
    UNKNOWN represents any invalid or irrelevant pin state.
*/
typedef enum
{
    PIN_CONF_OUT,
    PIN_CONF_IN_DOWN,
    PIN_CONF_IN_UP,
    UNKNOWN,
} PinState;

void gpio_pin_push_pull_init(GPIO_TypeDef *port, uint8_t pin_index);

/*
    Configures GPIO pin to input pulled down. 
*/
void gpio_pin_input_pull_down_init(GPIO_TypeDef *port, uint8_t pin_index);

/*
    Configures GPIO pin to input pulled up.
*/
void gpio_pin_input_pull_up_init(GPIO_TypeDef *port, uint8_t pin_index);

/*
    Enables the peripheral clock for the given IO port
    Returns true if the supplied port is valid
    Otherwise returns false.
*/
bool gpio_clock_enable(GPIO_TypeDef *port);

/*
    Uses atomic bit set/reset to modify pin's output data register.
*/
void gpio_pin_set_reset(GPIO_TypeDef *port, uint8_t pin_index, bool set);

/*
    Reads pin's bit in the input data register.
    Returns true if the bits value is 1.
    Returns false if the bits value is 0.
*/
bool gpio_pin_input_read(GPIO_TypeDef *port, uint8_t pin_index);

/*
    Returns the pin state if it is valid
    Returns unknown if the pin state is invalid
*/
PinState get_pin_state(GPIO_TypeDef *port, uint8_t pin_index);

#endif
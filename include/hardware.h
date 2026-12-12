#include <stdint.h>

#include "stm32f1xx.h"

void gpio_pin_push_pull_init(GPIO_TypeDef *port, uint8_t pin_index);

/*
    Configures a GPIO pin to input pulled down. 
*/
void gpio_pin_input_pull_down_init(GPIO_TypeDef *port, uint8_t pin_index);
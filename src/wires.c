#include <stdbool.h>
#include <stdint.h>

#include "stm32f1xx.h"
#include "wires.h"
#include "hardware.h"

void halt_and_report_error(void)
{
    // Enabling GPIO clock
    gpio_clock_enable(DEBUG_LED_PORT);

    // Initialising pin to output
    gpio_pin_push_pull_init(DEBUG_LED_PORT, DEBUG_LED_PIN_INDEX);

    // Setting pin to high.
    gpio_pin_set_reset(DEBUG_LED_PORT, DEBUG_LED_PIN_INDEX, true);

    while (true);
}
#include <stdint.h>

#include "interface.h"
#include "hardware.h"

/*
    Configures gpio pin for all the interface components
*/
void configure_interface_gpio(void)
{
    gpio_pin_push_pull_init(
        OUT_ACK_PORT, 
        OUT_ACK_PIN_INDEX
    );
    gpio_pin_push_pull_init(
        OUT_REQ_PORT, 
        OUT_REQ_PIN_INDEX
    );
    gpio_pin_push_pull_init(
        OUT_ERR_WIRE_0_PORT, 
        OUT_ERR_WIRE_0_PIN_INDEX
    );
    gpio_pin_push_pull_init(
        OUT_ERR_WIRE_1_PORT, 
        OUT_ERR_WIRE_1_PIN_INDEX
    );
    gpio_pin_push_pull_init(
        OUT_STATUS_0_PORT, 
        OUT_STATUS_0_PIN_INDEX
    );
    gpio_pin_push_pull_init(
        OUT_STATUS_1_PORT, 
        OUT_STATUS_1_PIN_INDEX
    );
}

/*
    Writes the status value in binary onto the status LEDs
*/
void update_status_leds(CableTestStatus status)
{
    gpio_pin_set_reset(
        OUT_STATUS_0_PORT,
        OUT_STATUS_0_PIN_INDEX,
        status & 1U
    );

    gpio_pin_set_reset(
        OUT_STATUS_1_PORT, 
        OUT_STATUS_1_PIN_INDEX,
        status & (1U << 1)
    );
}

/*
    Updates the status of the gpio pin driving the OUT_ACK led.
*/
void update_out_ack_led(bool value)
{
    gpio_pin_set_reset(
        OUT_ACK_PORT, 
        OUT_ACK_PIN_INDEX, 
        value
    );
}

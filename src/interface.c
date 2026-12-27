#include <stdbool.h>
#include <stdint.h>

#include "interface.h"
#include "hardware.h"
#include "cable_test_routines.h"

/*
    Configures gpio pin for all the interface components
*/
void configure_interface_gpio(void)
{
    /*
        Output Pins
    */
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

    /*
        Input Pins
    */
    gpio_pin_input_pull_up_init(
        IN_REQ_PORT, 
        IN_REQ_PIN_INDEX
    );
}

/*
    Displays the status value in binary on the status LEDs
*/
void update_out_status_leds(CableTestStatus status)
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
    Displays the wire_index in binary on the status LEDs
    wire_index < 4
*/
void update_out_err_wire_leds(uint8_t wire_index)
{
    gpio_pin_set_reset(
        OUT_ERR_WIRE_0_PORT, 
        OUT_ERR_WIRE_0_PIN_INDEX, 
        wire_index & 1U
    );

    gpio_pin_set_reset(
        OUT_ERR_WIRE_1_PORT, 
        OUT_ERR_WIRE_1_PIN_INDEX, 
        wire_index & (1U << 1)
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


/*
    Updates the status of the gpio pin driving the OUT_REQ led.
*/
void update_out_req_led(bool value)
{
    gpio_pin_set_reset(
        OUT_REQ_PORT,
        OUT_REQ_PIN_INDEX,
        value
    );
}

/*
    Reads the status of the gpio pin connected to the IN_REQ button.
    Returns true if the button is pushed.
    Returns false if the button is not pushed.
*/
bool read_in_req_button(void)
{
    return !gpio_pin_input_read(
        IN_REQ_PORT, 
        IN_REQ_PIN_INDEX
    );
}

// Resets all the flag and status LEDS.
void reset_interface_leds(void)
{
    update_out_status_leds(0);
    update_out_err_wire_leds(0);

    update_out_req_led(false);
    update_out_ack_led(false);
}

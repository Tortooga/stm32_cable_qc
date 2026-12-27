#ifndef INTERFACE_H
#define INTERFACE_H
#include <stdint.h>
#include <stdbool.h>

#include "cable_test_routines.h"
#include "stm32f103xb.h"
#include "stm32f1xx.h"

#define OUT_ACK_PORT GPIOB
#define OUT_ACK_PIN_INDEX 13

#define OUT_REQ_PORT GPIOB
#define OUT_REQ_PIN_INDEX 14

#define IN_REQ_PORT GPIOB
#define IN_REQ_PIN_INDEX 15

#define OUT_ERR_WIRE_1_PORT GPIOB
#define OUT_ERR_WIRE_1_PIN_INDEX 6

#define OUT_ERR_WIRE_0_PORT GPIOB
#define OUT_ERR_WIRE_0_PIN_INDEX 7

#define OUT_STATUS_1_PORT GPIOB
#define OUT_STATUS_1_PIN_INDEX 8

#define OUT_STATUS_0_PORT GPIOB
#define OUT_STATUS_0_PIN_INDEX 9

/*
    Configures gpio for all the interface componenents
*/
void configure_interface_gpio(void);

/*
    Displays the status value in binary on the status LEDs
*/
void update_out_status_leds(CableTestStatus status);

/*
    Updates the status of the gpio pin driving the OUT_ACK led.
*/
void update_out_ack_led(bool value);

/*
    Updates the status of the gpio pin driving the OUT_REQ led.
*/
void update_out_req_led(bool value);

/*
    Displays the wire_index in binary on the status LEDs
    wire_index < 4
*/
void update_out_err_wire_leds(uint8_t wire_index);

/*
    Reads the status of the gpio pin connected to the IN_REQ button.
    Returns true if the button is pushed.
    Returns false if the button is not pushed.
*/
bool read_in_req_button(void);

// Resets all status LEDs while keeping flags.
void reset_interface_status_leds(void);

#endif
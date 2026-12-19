#include <stdbool.h>
#include <stdint.h>
#include <sys/types.h>


#include "stm32f103xb.h"
#include "stm32f1xx.h"
#include "hardware.h"

/* GPIO */

// Index of the first pin addressed in GPIOx_CRH
#define FIRST_HIGH_REGISTER_INDEX 8

// Amount to offset indices by to get their CRH index
#define CRH_INDEX_ADJUSTMENT_TERM -FIRST_HIGH_REGISTER_INDEX

// The amount of bits allocated to a given pin in a GPIO configuration register
#define CR_FIELD_WIDTH 4

// The value to offset the pin index by when reseting it using BSRR
#define BSRR_RESET_PIN_OFFSET 16

/* Configuration Register Bit Masks */

// Push pull output at 2MHz
#define CR_PUSH_PULL_BIT_MASK 0b0010

// Input (pull-down is configured in ODR)
#define CR_INPUT_BIT_MASK 0b1000


bool section_is_equal_to_mask(uint32_t bit_mask, uint32_t reg, uint8_t first_bit_index, uint8_t section_width);


/*
    Clears GPIO pin's configuration bits.
    Returns pin's index relative to configuration register.
    out_cr_is_high indicates that the pins configuration register is CRH.
*/
uint8_t gpio_pin_cr_clear(GPIO_TypeDef *port, uint8_t pin_index, bool *out_cr_is_high)
{
    *out_cr_is_high = false;

    if (pin_index >= FIRST_HIGH_REGISTER_INDEX)
    {
        /* The pin's configuration register is CRH */

        *out_cr_is_high = true;

        // High register starts from 0 again.
        const uint8_t crh_pin_index = pin_index - FIRST_HIGH_REGISTER_INDEX;


        const uint16_t crh_pin_first_bit_index = CR_FIELD_WIDTH * crh_pin_index;
        const uint16_t crh_pin_bit_upper_lim = crh_pin_first_bit_index + CR_FIELD_WIDTH;

        // Clearing the pin's configuration bits
        for (uint16_t i = crh_pin_first_bit_index; i < crh_pin_bit_upper_lim; i++)
        {
            port->CRH &= ~(1U << i);
        }

        return crh_pin_index;
    }
    else
    {
        /* The pin's configuration register is CRl */

        const uint16_t crl_pin_first_bit_index =  CR_FIELD_WIDTH * pin_index;
        const uint16_t crl_pin_bit_upper_lim = crl_pin_first_bit_index + CR_FIELD_WIDTH;
        
        // Clearing the pin's configuration bits
        for (uint16_t i = crl_pin_first_bit_index; i < crl_pin_bit_upper_lim; i++)
        {
            port->CRL &= ~(1U << i);
        }
        
        return pin_index;
    }
}

/*
    Configures a GPIO pin to general purpose output push-pull,
    with a maximum output speed of 2MHz. It initializes the pins 
    to LOW.
*/
void gpio_pin_push_pull_init(GPIO_TypeDef *port, uint8_t pin_index)
{
    bool cr_is_high;
    uint8_t cr_pin_index = gpio_pin_cr_clear(port, pin_index, &cr_is_high);
    
    /* Initialising output value to low in ODR */
    gpio_pin_set_reset(port, pin_index, false);

    /* Setting Configuration in CR register */
    
    if (cr_is_high)
    {   
        port->CRH |= CR_PUSH_PULL_BIT_MASK << (cr_pin_index * CR_FIELD_WIDTH);
    }
    else
    {
        port->CRL |= CR_PUSH_PULL_BIT_MASK << (cr_pin_index * CR_FIELD_WIDTH);
    }

}

/*
    Configures GPIO pin's control register to input.
    Does not modify ODR (does not pull -up or -down) 
*/
void gpio_pin_input_init(GPIO_TypeDef *port, uint8_t pin_index)
{
    bool cr_is_high;
    uint8_t cr_pin_index = gpio_pin_cr_clear(port, pin_index, &cr_is_high);

    // Setting the relevant bits in the control register
    if (cr_is_high)
    {
        port->CRH |= CR_INPUT_BIT_MASK << (cr_pin_index * CR_FIELD_WIDTH);
    }
    else
    {
        port->CRL |= CR_INPUT_BIT_MASK << (cr_pin_index * CR_FIELD_WIDTH);
    }
}

/*
    Configures GPIO pin to input pulled down. 
*/
void gpio_pin_input_pull_down_init(GPIO_TypeDef *port, uint8_t pin_index)
{
    // Preparing pull down setting by clearing corresponding ODR bit
    gpio_pin_set_reset(port, pin_index, false);

    // Modifying configuration register to initialise pin as input
    gpio_pin_input_init(port, pin_index);
}

/*
    Configures GPIO pin to input pulled up.
*/
void gpio_pin_input_pull_up_init(GPIO_TypeDef *port, uint8_t pin_index)
{
    // Preparing pull up setting by setting corresponding ODR bit
    gpio_pin_set_reset(port, pin_index, true);

    // Modifying configuration register to initialise pin as input
    gpio_pin_input_init(port, pin_index);
}

/*
    Enables the peripheral clock for the given IO port
    Returns true if the supplied port is valid
    Otherwise returns false.
*/
bool gpio_clock_enable(GPIO_TypeDef *port)
{
    if (port == GPIOA)
    {
        RCC->APB2ENR |= (1U << 2);
        return true;
    }

    if (port == GPIOB)
    {
        RCC->APB2ENR |= (1U << 3);
        return true;
    }

    if (port == GPIOC)
    {
        RCC->APB2ENR |= (1U << 4);
        return true;
    }

    if (port == GPIOD)
    {
        RCC->APB2ENR |= (1U << 5);
        return true;
    }

    if (port == GPIOE)
    {
        RCC->APB2ENR |= (1U << 6);
        return true;
    }

    return false;
}

/*
    Uses atomic bit set/reset to modify pin's output data register.
*/
void gpio_pin_set_reset(GPIO_TypeDef *port, uint8_t pin_index, bool set)
{
    uint8_t offset = 0;

    if (!set)
    {
        offset = BSRR_RESET_PIN_OFFSET;
    }

    port->BSRR = 1U << (pin_index + offset);
}

/*
    Reads pin's bit in the input data register.
    Returns true if the bits value is 1.
    Returns false if the bits value is 0.
*/
bool gpio_pin_input_read(GPIO_TypeDef *port, uint8_t pin_index)
{
    return port->IDR & (1U << pin_index);
}

/*
    Returns the pin state if it is valid
    Returns unknown if the pin state is invalid
*/
PinState get_pin_state(GPIO_TypeDef *port, uint8_t pin_index)
{
    volatile uint32_t *config_reg;
    uint8_t adjusted_pin_index;

    if (pin_index >= FIRST_HIGH_REGISTER_INDEX)
    {
        adjusted_pin_index = pin_index + CRH_INDEX_ADJUSTMENT_TERM;
        config_reg = &port->CRH; 
    }
    else
    {
        adjusted_pin_index = pin_index;
        config_reg = &port->CRL;
    }

    const uint8_t first_bit_index = CR_FIELD_WIDTH * adjusted_pin_index;

    if (section_is_equal_to_mask(
        CR_PUSH_PULL_BIT_MASK, 
        *config_reg, 
        first_bit_index, 
        CR_FIELD_WIDTH))
    {
        return PIN_CONF_OUT;
    }
    
    if (section_is_equal_to_mask(
        CR_INPUT_BIT_MASK,
        *config_reg,
        first_bit_index,
        CR_FIELD_WIDTH
    ))
    {
        if (port->ODR & (1U << pin_index))
        {
            return PIN_CONF_IN_UP;
        }

        return PIN_CONF_IN_DOWN;
    }

    return UNKNOWN;
}

/*
    Compares bit mask to a section of bits within a register.
    section_width is the width of the bit mask; section_width + first_bit_index < 32 bits.
*/
bool section_is_equal_to_mask(uint32_t bit_mask, uint32_t reg, uint8_t first_bit_index, uint8_t section_width)
{
    // This bit mask contains a '1' in the position of the relevent bits in reg and '0' in the other positions
    const uint32_t target_bits_mask = (~(~0U << section_width) << first_bit_index);
    
    // This value only expresses the '1's present within the relevent bits in the reg
    const uint32_t target_bits = reg & target_bits_mask;
    
    return target_bits == (bit_mask << first_bit_index);
}
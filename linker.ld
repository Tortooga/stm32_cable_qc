MEMORY
{
    FLASH (rx) : ORIGIN = 0x08000000, LENGTH = 64k
    SRAM (rwx) : ORIGIN = 0x20000000, LENGTH = 20k
}

ENTRY(Reset_Handler)

SECTIONS
{
    .isr_vector : ALIGN(256) 
    {
        KEEP(*(.isr_vector))
    } >FLASH

    .text : ALIGN(4)  
    {
        *(.rodata*)
        . = ALIGN(4);
        *(.text*)
    } >FLASH

    .data : ALIGN(4)  
    {
        _sdata_vma = .;
        *(.data*)
        _edata_vma = .;
    } >SRAM AT> FLASH

    .bss : ALIGN(4) 
    {
        _sbss = .;
        *(.bss*)
        _ebss = .;
    } >SRAM
}

_sdata_lma = LOADADDR(.data);
_edata_lma = _sdata_lma + SIZEOF(.data);

_estack = ORIGIN(SRAM) + LENGTH(SRAM);
_stack_size = 2k;
_stack_bottom = _estack - _stack_size;

ASSERT(_ebss <= _stack_bottom, "Stack Collides with Static RAM reservation");
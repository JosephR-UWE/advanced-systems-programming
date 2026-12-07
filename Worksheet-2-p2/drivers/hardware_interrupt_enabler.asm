
BITS 32

section .text

global enable_hardware_interrupts
global disable_hardware_interrupts

; Enable hardware interrupts
enable_hardware_interrupts:
    sti
    ret

; Disable hardware interrupts
disable_hardware_interrupts:
    cli
    ret


BITS 32

section .text

extern interrupt_handler

; Interrupts where the CPU does not automatically push an error code
%macro no_error_code_interrupt_handler 1
global interrupt_handler_%1

interrupt_handler_%1:
    push dword 0       ; Add a dummy error code
    push dword %1      ; Add the interrupt number
    jmp common_interrupt_handler
%endmacro

; Interrupts where the CPU already pushes an error code
%macro error_code_interrupt_handler 1
global interrupt_handler_%1

interrupt_handler_%1:
    push dword %1      ; Add the interrupt number
    jmp common_interrupt_handler
%endmacro

common_interrupt_handler:

    ; Save registers in reverse order so that the stack
    ; matches the field order in struct cpu_state.
    push edi
    push esi
    push ebp
    push edx
    push ecx
    push ebx
    push eax

    ; Call the C interrupt handler
    call interrupt_handler

    ; Restore the original register values
    pop eax
    pop ebx
    pop ecx
    pop edx
    pop ebp
    pop esi
    pop edi

    ; Remove the interrupt number and error code
    add esp, 8

    ; Return from the interrupt
    iret

; Keyboard interrupt (IRQ1, remapped to interrupt 33)
no_error_code_interrupt_handler 33

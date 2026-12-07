
global load_idt

; Load the Interrupt Descriptor Table
; [esp + 4] = address of the IDT structure
; [esp]     = return address

load_idt:
    mov eax, [esp + 4]  ; Get the IDT structure address
    lidt [eax]          ; Load the IDT into the CPU
    ret                 ; Return to the C function

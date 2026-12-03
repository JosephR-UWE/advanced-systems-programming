%include "asm_io.inc"

segment .data
    start_msg db "Enter the starting number (1-100): ", 0
    end_msg db "Enter the ending number (1-100): ", 0
    result_msg db "The sum of your range is: ", 0
    error_msg db "Error: Invalid range. Please enter values between 1 and 100, with the start not greater than the end.", 0

segment .bss
    numbers resd 100
    start_num resd 1
    end_num resd 1

segment .text
global asm_main

asm_main:
    pusha

    ; Initialise array with numbers 1 to 100
    mov edi, numbers
    mov ecx, 1

initialise_loop:
    mov [edi], ecx
    add edi, 4
    inc ecx
    cmp ecx, 101
    jl initialise_loop

    ; Ask for the starting number
    mov eax, start_msg
    call print_string
    call read_int
    mov [start_num], eax

    ; Ask for the ending number
    mov eax, end_msg
    call print_string
    call read_int
    mov [end_num], eax

    ; Validate starting number >= 1
    mov eax, [start_num]
    cmp eax, 1
    jl invalid_range

    ; Validate starting number <= 100
    cmp eax, 100
    jg invalid_range

    ; Validate ending number >= 1
    mov eax, [end_num]
    cmp eax, 1
    jl invalid_range

    ; Validate ending number <= 100
    cmp eax, 100
    jg invalid_range

    ; Validate start is not greater than end
    mov eax, [start_num]
    cmp eax, [end_num]
    jg invalid_range

    ; Calculate the sum of the selected range
    mov edi, numbers

    ; Convert starting number to its array offset
    mov eax, [start_num]
    dec eax
    imul eax, 4
    add edi, eax

    ; Calculate how many elements to add
    mov ecx, [end_num]
    sub ecx, [start_num]
    inc ecx

    ; Clear EAX to hold the running total
    mov eax, 0

sum_loop:
    add eax, [edi]
    add edi, 4
    loop sum_loop

    ; Display the result
    mov edx, eax

    mov eax, result_msg
    call print_string

    mov eax, edx
    call print_int
    call print_nl

    jmp program_end

invalid_range:
    mov eax, error_msg
    call print_string
    call print_nl

program_end:
    popa
    mov eax, 0
    ret

%include "asm_io.inc"

segment .data
    result_msg db "The sum of the array is: ", 0 ;prepare text segment for end of code

segment .bss
    numbers resd 100       ; Reserve space for 100 seperate integers
    total resd 1           ; Stores the final sum

segment .text
global asm_main

asm_main:
    pusha

    ; Initialise the array with values 1 to 100
    mov edi, numbers       ; edi points to the beginning of the array
    mov ecx, 1             ; ecx is the number we want to store

initialise_loop:
    mov [edi], ecx         ; Store the current number in the array
    add edi, 4             ; Move to the next integer (4 bytes)
    inc ecx                ; Increase the number
    cmp ecx, 101           ; Have we reached 101?
    jl initialise_loop     ; if not, continue

    ; Calculate the sum of the array
    mov edi, numbers       ; Reset edi to the beginning of the array
    mov ecx, 100           ; There are 100 elements
    mov eax, 0             ; eax will hold the running total

sum_loop:
    add eax, [edi]         ; Add the current array element to Eeax
    add edi, 4             ; Move to the next element
    loop sum_loop          ; Decrease ecx and repeat until zero

    mov [total], eax       ; Save the final sum

    ; Display the result
    mov eax, result_msg
    call print_string

    mov eax, [total]
    call print_int
    call print_nl

    popa
    mov eax, 0
    ret

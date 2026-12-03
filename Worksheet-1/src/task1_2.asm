%include "asm_io.inc"
; text copied from slide 22
segment .data
   ;print text so user knows what to input
    msg1 db "Enter a number: ", 0
    msg2 db "The sum of ", 0
    msg3 db " and ", 0
    msg4 db " is: ", 0

segment .bss
    integer1 resd 1      ; First integer
    integer2 resd 1      ; Second integer
    result resd 1        ; Result

segment .text
global asm_main

asm_main:
    pusha

    ; Ask for the first integer
    mov eax, msg1 ; pointer
    call print_string
    call read_int ; read first int
    mov [integer1], eax ; store in memory

    ; Ask for the second integer
    mov eax, msg1 ; pointer
    call print_string
    call read_int ; read second integer
    mov [integer2], eax

    ; Calculate the sum
    mov eax, [integer1] ; eax = first integer
    add eax, [integer2] ; eax += second integer
    mov [result], eax ; store the result

    ; Display the calculation
    mov eax, msg2 ; this is a pointer, move to the eax
    call print_string ; print result, repear for each variable

    mov eax, [integer1] ; this is a value
    call print_int

    mov eax, msg3 ; this is a pointer
    call print_string

    mov eax, [integer2] ; this is a value
    call print_int

    mov eax, msg4 ; this is a pointer
    call print_string

    mov eax, [result] ; this is a value
    call print_int

    call print_nl

    popa
    mov eax, 0
    ret

%include "asm_io.inc"

segment .data
   ; initialise integers
   integer1 dd 15 ;first Integer
   integer2 dd 6 ;second integer
segment .bss
   result resd 1 ; variable to store result

segment .text
   global asm_main

asm_main:
   pusha ; save general purpose registers

   mov eax, [integer1] ; load the first integer into eax
   add eax, [integer2] ; load the second integer

   ;eax is used for accumulator based operations, math, data, function and return values

   mov [result], eax ; store the result in memory

   call print_int ; print value in the eax register
   call print_nl ; print newline for clarity in the terminal
   popa ;empty registers

   mov eax, 0 ; return to 0
   ret ; returns the function

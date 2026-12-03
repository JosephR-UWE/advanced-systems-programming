#Worksheet 1 - An Echo of Assembler

Joseph Rocheleau - 25021695

Task 1 - Basic Assembly Programming
1.1 Overview

Task 1 involved implementing two assembly language programs using NASM and linking them with a C driver program. The programs demonstrate basic arithmetic operations, memory storage, user input and output using the provided asm_io library.

The source files are located in the src directory.

1.2 C Driver – driver.c

The driver.c file acts as the entry point for both assembly programs. It allows the C environment to call the assembly function named asm_main.


<img src="./screenshots/Driver.cScreenshot.png" alt="Driver C source code" width="700">


The asm_main function is declared with the cdecl calling convention, allowing it to be called correctly from the C program. The main function then calls asm_main and returns its status code.

This means the same C driver can be reused for both assembly programs.

After it's compiled, it looks like this:

<img src="./screenshots/CompilingDiver.png" alt="Driver compilation" width="700">

This is because the compiled files are no longer read as plaintext and are left unreadable to normal people.
1.3 Program 1 – Adding Two Stored Integers

The first assembly program, task1.asm, follows the example from Week 8, Slide 18. It stores two predefined integers in memory, adds them together and displays the result.

<img src="./screenshots/Task1.asm.png" alt="Task 1 assembly source code" width="700">

The main arithmetic operations are:

mov eax, [integer1]
add eax, [integer2]
mov [result], eax
call print_int

The first instruction loads the value of integer1 into the EAX register. The second adds integer2 to the value already held in EAX. The result is then stored in memory and displayed using print_int.

EAX is used as the accumulator for the arithmetic operation.

1.4 Compiling and Running Program 1

The following commands were used to assemble and link the program:

nasm -f elf asm_io.asm -o asm_io.o
gcc -m32 -c driver.c -o driver.o
nasm -f elf task1.asm -o task1.o
gcc -m32 -no-pie driver.o task1.o asm_io.o -o task1


<img src="./screenshots/CompilingTask1.png" alt="Task 1 compilation" width="700">

As you can see I had some difficulty at first, this was just a copying error on my part but it shows why assembly language needs to be precise

NASM converts the assembly source into object files, while GCC compiles the C driver and links the object files together to create the executable.

The -m32 option targets 32-bit architecture, while -no-pie avoids the relocation issue encountered during linking.

The program was executed using:

./task1

The program successfully outputs 21, confirming that the two stored integers, 15 and 6, have been added correctly.

1.5 Program 2 – Adding Two User-Entered Integers

The second assembly program, task1_2.asm, builds on the first example. Instead of using predefined values, it asks the user to enter two integers, adds them together and displays the calculation and result.

<img src="./screenshots/Task1_2.asm.png" alt="Task 1.2 assembly source code" width="700">

The program uses print_string to display prompts and read_int to receive integer input from the user. Each input is stored in memory before being loaded into EAX for the addition.

It then uses print_string and print_int to display the calculation in a readable format.

1.6 Compiling and Running Program 2

The second program was assembled and linked using:

nasm -f elf task1_2.asm -o task1_2.o
gcc -m32 -no-pie driver.o task1_2.o asm_io.o -o task1_2

<img src="./screenshots/CompilingTask1.png" alt="Task 1 compilation" width="700">

The executable was then run using:

./task1_2

Testing with the values 15 and 6 produced the expected result of 21. This demonstrates that the program can accept user input, perform the addition and display the result correctly.

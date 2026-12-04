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

<img src="./screenshots/Task1_run.png" alt="Task 1 run" width="700">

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

Testing with the values 12 and 16 produced the expected result of 28. This demonstrates that the program can accept user input, perform the addition and display the result correctly.

<img src="./screenshots/Task1_2_run.png" alt="Task 1_2 Running" width="700">




------------------------------------------------------------------------------

# Task 2 – Loops, Conditionals and Arrays

The aim of this task was to develop an understanding of how loops and conditional statements can be implemented using x86 Assembly. Using sections 2.2 and 2.3 of the *PC Assembly Language* reference book, I translated the required programming logic into Assembly using the supplied `asm_io` library and the existing C driver.

Three programs were developed:

1. Welcome Message (`task2_welcome.asm`)** – Requests the user's name and a repetition count. It checks that the count is greater than 50 and less than 100 before printing the welcome message the requested number of times. An error message is displayed if the input is outside this range.
2. Array Summation (`task2_array.asm`)** – Creates an array containing the integers 1 to 100, then iterates through the array to calculate and display the total.
3. Range Summation (`task2_range.asm`)** – Extends the array program by asking the user for a starting and ending value. It validates the range before calculating and displaying the sum of the selected elements.

# Program 1 – Welcome Message

The first program demonstrates user input, conditional statements and loops.

<img src="./screenshots/Task2_run.png" alt="Task 2 Run" width="700">

Here is the program running, as you can see it runs as expected to the explanation below

The user's name is read one character at a time using `read_char` and stored in a memory buffer. The program then requests a repetition count and uses `CMP` with conditional jump instructions to check that the value is greater than 50 and less than 100.

If the value is valid, a loop repeatedly displays the welcome message until the counter reaches zero. Otherwise, an error message is displayed.

Key Assembly instructions used:

- `CMP` – Compares two values and updates the processor flags.
- `JLE` and `JGE` – Perform conditional jumps based on the comparison.
- `DEC` – Decreases the repetition counter.
- `JNE` – Repeats the loop while the counter is not zero.
- `read_char` – Reads individual characters from user input.

# Program 2 – Array Summation

The second program demonstrates how arrays can be created, initialised and accessed using Assembly.

Space for 100 integers is reserved using `resd 100`. The array is initialised using a loop, storing values from 1 to 100. The program then iterates through the array, adding each element to a running total held in `EAX`.

The `EDI` register is used as a pointer to the current array element. It is increased by four bytes after each iteration because each integer occupies four bytes.

The `LOOP` instruction automatically decreases `ECX` and repeats the loop until the counter reaches zero.

The expected result is **5050**, which is the sum of all integers from 1 to 100.



Here is the program running and some of the aformentioned code:

<img src="./screenshots/Sum_of_array.png" alt="Sum Of Array" width="700">
<img src="./screenshots/Task2_array_run.png" alt="Task 2 Array Run" width="700">
<img src="./screenshots/Array_loop_code.png" alt="Array Loop Code" width="700">
# Program 3 – Range Summation

The final program extends the previous array program by allowing the user to specify which section of the array should be summed.

I created a new file ('Task2_range'), it has a lot of similarities to the previous program (task2_array) as it is an extension that allows user input to limit where the loop begins and ends

The user enters a starting and ending number. Conditional comparisons check that both values are within the valid range of 1 to 100, and that the starting value is not greater than the ending value.

The starting value is converted into an array offset by subtracting one and multiplying by four. This allows the program to locate the correct starting element in memory.

The program calculates how many elements are included in the selected range and uses a loop to add them together. If the range is invalid, an error message is displayed instead.

Here are some screenshots of the code and examples of it running and input validation working as expected:

<img src="./screenshots/Task2_range.png" alt="task 2 range" width="700">
<img src="./screenshots/task2_range_run.png" alt="task 2 range run" width="700">

# Conclusion

This task provided practical experience with Assembly control structures, including conditional jumps, loops, arrays and memory addressing. It also demonstrated how higher-level programming concepts can be implemented using processor registers, comparisons and jump instructions.



# Task 3 – Automating Compilation Using Make

# Overview

The aim of this task was to use the `make` build automation tool to simplify the compilation and linking process for the programs developed in Tasks 1 and 2.

Previously, each Assembly program had to be compiled and linked individually using NASM and GCC. A Makefile was created to automate this process, allowing all five executable programs to be built using a single command.

# Makefile Implementation

A Makefile was created in the root directory of the repository. It contains a series of rules defining the targets, prerequisites and commands required to build each executable.

The Makefile uses the following tools:

- **NASM** – Assembles the `.asm` source files into object files.
- **GCC** – Compiles the C driver and links the object files into executable programs.
- **Make** – Manages the build process by checking dependencies and determining which files need to be rebuilt.

The `SRC` variable specifies the location of the Worksheet 1 source files, while the `PROGRAMS` variable lists all five executable programs.

# Build Targets

The Makefile includes the following targets:

- all – The default target, which builds all five executable programs.
- task1 – Builds the first Task 1 Assembly program.
- task1_2 – Builds the second Task 1 Assembly program.
- task2_welcome – Builds the Task 2 welcome message program.
- task2_array – Builds the Task 2 array summation program.
- task2_range – Builds the Task 2 range summation program.
- clean – Removes generated object files and executable programs.

Each executable has dependencies on its Assembly source file, the C driver object file and the Assembly support library object file. This ensures that the required files are available before linking takes place.

The NASM `-I` option is also used to specify the directory containing `asm_io.inc`, allowing the assembler to locate the required include file.

<img src="./screenshots/MakeFileCompileExample.png" alt="Makefilecode" width="700">


# Building the Programs

To build all five programs, the following command is executed from the repository root:

```bash
make
```

Make checks the dependencies for each target and executes the necessary NASM and GCC commands to generate the executables.

Individual programs can also be built by specifying their target. For example:

```bash
make Worksheet-1/src/task2_array
```

To remove the generated object files and executables, the following command is used:

```bash
make clean
```

# Testing and Results

The Makefile was tested by first running `make clean` to remove previously generated files, followed by `make` to rebuild all five programs.

A second execution of `make` confirmed that the build system recognised that the programs were already up to date and did not unnecessarily recompile them.

This demonstrated how Make uses file dependencies and timestamps to avoid repeating compilation steps when the source files have not changed.


Here is the make file running for the first time, where it compiles all the files and stores them within src

<img src="./screenshots/Makefilerunning.png" alt="Makefilerunning" width="700">

When running the makefile a second time, it declares there are no more actions to perform, proving the compiled files are all within the src file now

<img src="./screenshots/MakeReRun.png" alt="MakeReRun" width="700">
# Conclusion

This task demonstrated how Make can automate the compilation and linking of multiple Assembly programs. By defining targets, prerequisites and recipes in a Makefile, the build process became more efficient and easier to manage.

It also provided experience with build dependencies and demonstrated how individual targets can be built independently or collectively through the default `all` target.

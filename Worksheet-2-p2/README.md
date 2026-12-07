# Worksheet 2 Part 2 – Inputs and Interrupts

## 1. Introduction

This project implements keyboard input and a basic command-line terminal for a simple operating system. It builds on previous operating system work by introducing hardware keyboard interrupts, an input buffer, line-based input, and a command interpreter.

The work is divided into three main tasks:

- **Task 1 – Keyboard Display:** Configure keyboard interrupts and display key presses on the framebuffer.
- **Task 2 – Input Buffer API:** Store keyboard input in a circular buffer and provide functions for retrieving individual characters and complete lines.
- **Task 3 – Terminal:** Implement a basic terminal that accepts commands, processes arguments, and executes the corresponding functions.

The operating system is written primarily in C, with NASM assembly used for low-level operations. It is compiled as a freestanding 32-bit kernel and tested using QEMU.

## 2. Project Structure

```text
Worksheet-2-p2/
│
├── Makefile
├── README.md
│
├── drivers/
│   ├── framebuffer.c
│   ├── framebuffer.h
│   ├── io.asm
│   ├── io.h
│   ├── types.h
│   ├── pic.c
│   ├── pic.h
│   ├── interrupts.c
│   ├── interrupts.h
│   ├── interrupt_handlers.asm
│   ├── interrupt_asm.asm
│   ├── hardware_interrupt_enabler.asm
│   ├── hardware_interrupt_enabler.h
│   ├── keyboard.c
│   ├── keyboard.h
│   ├── input.c
│   ├── input.h
│   ├── terminal.c
│   └── terminal.h
│
├── source/
│   ├── kmain.c
│   ├── loader.asm
│   └── link.ld
│
├── iso/
│   └── boot/
│       └── grub/
│
└── screenshots/
    ├── FinalOS.png
    ├── input buffer test.png
    ├── Inputreadingio.asm.png
    ├── Keyboard interrupt test.png
    ├── T3runfirst.png
    └── Updatingheaders.png
```

## 3. Task 1 – Keyboard Display

### 3.1 Keyboard Interrupt Handling

The first task involved configuring the operating system to receive keyboard input through hardware interrupts.

The Interrupt Descriptor Table (IDT) was configured to handle keyboard interrupts. The Programmable Interrupt Controller (PIC) was also configured so that the keyboard interrupt (IRQ1) could be received by the CPU.

When a key is pressed, the keyboard controller provides a scan code. The keyboard driver converts supported scan codes into their corresponding characters. Key releases are ignored so that characters are only processed when keys are pressed.

The interrupt handler then sends the resulting character to the framebuffer for display.

The keyboard implementation also handles special keys:

- **Enter:** Produces a newline.
- **Backspace:** Removes the previous character from the display.
- **Ordinary keys:** Display their corresponding characters.

### 3.2 Testing

The keyboard interrupt functionality was tested by running the operating system and entering characters using the keyboard. This confirmed that keyboard input could be received and displayed through the interrupt-handling mechanism.

<img src="screenshots/Keyboard interrupt test.png" alt="Keyboard interrupt test" width="700">

The low-level input/output implementation was also inspected as part of the keyboard and hardware interaction work.

<img src="screenshots/Inputreadingio.asm.png" alt="Input and output assembly implementation" width="700">

## 4. Task 2 – Input Buffer API

### 4.1 Circular Buffer Implementation

The second task introduced an input buffer so that keyboard input could be stored and retrieved separately from the keyboard interrupt handler.

A circular buffer was implemented in `drivers/input.c`, with its structure and function declarations provided in `drivers/input.h`.

The buffer uses two positions:

- **Head:** Indicates where the next character will be inserted.
- **Tail:** Indicates where the next character will be retrieved.

The buffer has a capacity of 128 positions. One position is reserved to distinguish a full buffer from an empty buffer, meaning that up to 127 characters can be stored at once.

When a character is received, `input_put()` calculates the next head position. If advancing the head would reach the tail, the buffer is full and the new character is rejected rather than overwriting unread input.

### 4.2 Retrieving Characters with `getc()`

The `getc()` function retrieves one character from the input buffer.

It checks whether the buffer contains data. If a character is available, it retrieves the character at the tail position and advances the tail, wrapping around when necessary.

If the buffer is empty, the function waits until input becomes available. Interrupts are briefly disabled while checking and retrieving the data, helping to prevent the keyboard interrupt from changing the buffer during that operation.

### 4.3 Reading Complete Lines with `readline()`

The `readline()` function builds on `getc()` to retrieve a complete line of input.

It continues reading characters until Enter is pressed. The characters are stored in the supplied character array, with space reserved for the null terminator.

The function also handles Backspace by moving the current position backwards when there is a character to remove. It checks the supplied buffer size before storing characters, preventing the input from exceeding the available space.

When Enter is pressed, the resulting string is null-terminated.

### 4.4 Testing

The input buffer was tested by entering text through the keyboard and checking that the operating system could receive and process the input.

<img src="screenshots/input buffer test.png" alt="Input buffer test" width="700">

## 5. Task 3 – Terminal

### 5.1 Terminal Implementation

The final task builds on the keyboard interrupt handling and input buffer developed in the previous tasks.

A terminal was implemented in `drivers/terminal.c`, with its public function declaration in `drivers/terminal.h`.

The terminal displays a prompt:

```text
myos>
```

It then waits for a complete line of input using `readline()`. Once the user presses Enter, the terminal processes the input and attempts to execute the requested command.

The terminal runs continuously in a loop, allowing multiple commands to be entered without restarting the operating system.

### 5.2 Command Structure and Function Pointers

A command structure is used to associate each command name with a function:

```c
typedef void (*command_function)(char *arguments);

struct terminal_command
{
    const char *name;
    command_function function;
};
```

This allows the terminal to store a command name alongside a pointer to the function responsible for executing it.

The available commands are stored in a command table:

| Command | Function |
|---|---|
| `help` | Displays the available commands. |
| `echo` | Displays the text supplied after the command. |
| `shutdown` | Halts the operating system. |

When a command is entered, the terminal separates the command name from its arguments. It then searches the command table for a matching name and calls the associated function.

This approach makes it straightforward to add further commands by creating a function and adding an entry to the command table.

### 5.3 Command Parsing and Error Handling

The terminal includes basic input parsing.

It first skips leading spaces and checks whether the input is empty. It then identifies the first word as the command name and separates it from any remaining arguments.

The command name is compared against the entries in the command table. If a match is found, the corresponding function is executed.

If no match is found, the terminal displays an unknown-command message and suggests using `help`.

Empty input is ignored, allowing the user to press Enter without causing an error.

### 5.4 Testing the Terminal

The completed terminal was tested by running the operating system in QEMU and entering commands through the keyboard.

The initial terminal run confirmed that the prompt appeared and that the operating system could receive terminal input.

<img src="screenshots/T3runfirst.png" alt="Initial terminal run" width="700">

The completed operating system was then tested with the terminal functionality in place.

<img src="screenshots/FinalOS.png" alt="Completed operating system terminal test" width="700">

The development process also involved updating the relevant headers and declarations to connect the new terminal and input functionality with the existing operating system components.

<img src="screenshots/Updatingheaders.png" alt="Updating project headers" width="700">

## 6. Compilation and Execution

The project uses the supplied Makefile to compile the assembly and C source files, link the kernel, and generate the bootable ISO image.

Run the following commands from the `Worksheet-2-p2` directory.

### 6.1 Clean Previous Build Files

```bash
make clean
```

This removes generated build files so that the project can be rebuilt from a clean state.

### 6.2 Compile the Operating System

```bash
make
```

This assembles the NASM files, compiles the C source files using the configured 32-bit freestanding compiler options, links the kernel, and generates the ISO image.

### 6.3 Run the Operating System

```bash
make run
```

This launches the generated operating system image in QEMU.

## 7. Design Decisions

Several design decisions were made during implementation:

- **Circular buffer:** Allows input to be stored and retrieved without continually shifting existing characters.
- **Reserved buffer position:** Makes it possible to distinguish between full and empty buffer states.
- **Interrupt-based keyboard input:** Allows the operating system to respond to keyboard events without continuously polling the keyboard.
- **Separate input functions:** Keeps character retrieval and line reading separate from the terminal command-processing logic.
- **Function pointers:** Allow commands to be associated with their own functions through a command table.
- **Input size checks:** Prevent `readline()` from writing beyond the supplied character array.
- **Null termination:** Ensures that completed input lines can be processed as C strings.

## 8. Limitations and Possible Improvements

The implementation provides a basic working terminal, but there are several areas that could be improved:

- The keyboard mapping currently supports a limited set of unshifted US QWERTY characters.
- The circular buffer rejects new input when full rather than providing a user-facing overflow message.
- The terminal parser uses spaces to separate the command from its arguments and does not support quoted arguments.
- The terminal currently supports only three commands.
- Additional functionality such as command history, tab completion, and more advanced text editing could be added.

These improvements would make the terminal more flexible and user-friendly.

## 9. Conclusion

This worksheet brought together hardware interrupts, keyboard input, buffer management, and command processing to create a basic operating system terminal.

Task 1 established keyboard interrupt handling and framebuffer output. Task 2 introduced a circular input buffer and functions for retrieving characters and complete lines. Task 3 used these components to implement a command-line terminal with command parsing, function pointers, and basic error handling.

The completed operating system was compiled and tested using the Makefile and QEMU. The implementation demonstrates how low-level keyboard input can be passed through several layers of an operating system before being processed as a user-entered command.

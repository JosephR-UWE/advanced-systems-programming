
# Compiler and assembler
NASM = nasm
CC = gcc

# Directory containing Worksheet 1 source files
SRC = Worksheet-1/src

# All executable programs
PROGRAMS = $(SRC)/task1 $(SRC)/task1_2 \
           $(SRC)/task2_welcome $(SRC)/task2_array \
           $(SRC)/task2_range

# Default target: build every program
all: $(PROGRAMS)

# Compile the C driver
$(SRC)/driver.o: $(SRC)/driver.c
	$(CC) -m32 -c $< -o $@

# Compile the supplied Assembly support library
$(SRC)/asm_io.o: $(SRC)/asm_io.asm $(SRC)/asm_io.inc
	$(NASM) -I$(SRC)/ -f elf $< -o $@

# Task 1 - First program
$(SRC)/task1: $(SRC)/task1.asm $(SRC)/driver.o $(SRC)/asm_io.o
	$(NASM) -I$(SRC)/ -f elf $< -o $(SRC)/task1.o
	$(CC) -m32 -no-pie $(SRC)/driver.o $(SRC)/task1.o $(SRC)/asm_io.o -o $@

# Task 1 - Second program
$(SRC)/task1_2: $(SRC)/task1_2.asm $(SRC)/driver.o $(SRC)/asm_io.o
	$(NASM) -I$(SRC)/ -f elf $< -o $(SRC)/task1_2.o
	$(CC) -m32 -no-pie $(SRC)/driver.o $(SRC)/task1_2.o $(SRC)/asm_io.o -o $@

# Task 2 - Welcome program
$(SRC)/task2_welcome: $(SRC)/task2_welcome.asm $(SRC)/driver.o $(SRC)/asm_io.o
	$(NASM) -I$(SRC)/ -f elf $< -o $(SRC)/task2_welcome.o
	$(CC) -m32 -no-pie $(SRC)/driver.o $(SRC)/task2_welcome.o $(SRC)/asm_io.o -o $@

# Task 2 - Array summation program
$(SRC)/task2_array: $(SRC)/task2_array.asm $(SRC)/driver.o $(SRC)/asm_io.o
	$(NASM) -I$(SRC)/ -f elf $< -o $(SRC)/task2_array.o
	$(CC) -m32 -no-pie $(SRC)/driver.o $(SRC)/task2_array.o $(SRC)/asm_io.o -o $@

# Task 2 - Range summation program
$(SRC)/task2_range: $(SRC)/task2_range.asm $(SRC)/driver.o $(SRC)/asm_io.o
	$(NASM) -I$(SRC)/ -f elf $< -o $(SRC)/task2_range.o
	$(CC) -m32 -no-pie $(SRC)/driver.o $(SRC)/task2_range.o $(SRC)/asm_io.o -o $@

# Clean generated files
.PHONY: all clean

clean:
	rm -f $(SRC)/*.o $(PROGRAMS)


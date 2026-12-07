
#ifndef INPUT_H
#define INPUT_H

#include "types.h"

/* Maximum number of characters stored in the input buffer */
#define INPUT_BUFFER_SIZE 128

/* Circular buffer used to store keyboard input */
struct input_buffer
{
    char data[INPUT_BUFFER_SIZE];

    /* Position where the next character will be inserted */
    volatile u32int head;

    /* Position where the next character will be retrieved */
    volatile u32int tail;
};

/* Initialise the input buffer */
void input_init(void);

/* Insert a character into the input buffer */
void input_put(char character);

/* Retrieve one character from the input buffer */
char getc(void);

/* Retrieve a complete line of input */
void readline(char *buffer, u32int size);

#endif

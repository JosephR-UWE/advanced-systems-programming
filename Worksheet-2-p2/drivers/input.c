
#include "input.h"

/* The shared keyboard input buffer */
static struct input_buffer keyboard_buffer;

/*
 * Initialise the input buffer.
 * Both positions start at zero, meaning the buffer is empty.
 */
void input_init(void)
{
    keyboard_buffer.head = 0;
    keyboard_buffer.tail = 0;
}

/*
 * Insert a character into the circular buffer.
 * Reject the character if the buffer is full.
 */
void input_put(char character)
{
    u32int next_head;

    /* Calculate the next insertion position */
    next_head = (keyboard_buffer.head + 1) % INPUT_BUFFER_SIZE;

    /* Check whether advancing would overwrite unread input */
    if (next_head == keyboard_buffer.tail)
        return;

    /* Store the character and advance the head */
    keyboard_buffer.data[keyboard_buffer.head] = character;
    keyboard_buffer.head = next_head;
}
/* Check whether the input buffer is empty */
static int input_empty(void)
{
    return keyboard_buffer.head == keyboard_buffer.tail;
}

/*
 * Retrieve one character from the input buffer.
 * Wait until a character becomes available.
 */

/*
 * Retrieve one character from the input buffer.
 * Wait until a character becomes available.
 */
char getc(void)
{
    char character;

    while (1)
    {
        /* Temporarily disable interrupts while checking the buffer */
        __asm__ volatile ("cli" ::: "memory");

        if (!input_empty())
        {
            /* Retrieve the next available character */
            character = keyboard_buffer.data[keyboard_buffer.tail];

            /* Advance the tail, wrapping around when necessary */
            keyboard_buffer.tail =
                (keyboard_buffer.tail + 1) % INPUT_BUFFER_SIZE;

            /* Re-enable interrupts before returning */
            __asm__ volatile ("sti" ::: "memory");

            return character;
        }

        /*
         * Enable interrupts and halt.
         * A pending keyboard interrupt will wake the CPU.
         */
        __asm__ volatile ("sti; hlt" ::: "memory");
    }
}


/*
 * Read a line of input into the supplied character buffer.
 * Stop when Enter is pressed or the buffer reaches its limit.
 */
void readline(char *buffer, u32int size)
{
    u32int position = 0;
    char character;

    /* A zero-sized buffer cannot store anything */
    if (size == 0)
        return;

    while (1)
    {
        /* Retrieve the next character */
        character = getc();

        /* Enter finishes the line */
        if (character == '\n')
            break;

        /* Backspace removes the previous character */
        if (character == '\b')
        {
            if (position > 0)
                position--;

            continue;
        }

        /* Only store characters if space remains for '\0' */
        if (position < size - 1)
        {
            buffer[position] = character;
            position++;
        }
    }

    /* Terminate the string */
    buffer[position] = '\0';
}


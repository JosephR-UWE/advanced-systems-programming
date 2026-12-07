
#include "framebuffer.h"
#include "io.h"

/* VGA text framebuffer settings */
#define FB_ADDRESS 0xB8000
#define FB_WIDTH 80
#define FB_HEIGHT 25

/* Pointer to the VGA framebuffer */
static volatile unsigned char *framebuffer =
    (volatile unsigned char *)FB_ADDRESS;

/* Current cursor position */
static unsigned short cursor_x = 0;
static unsigned short cursor_y = 0;

/* Default: white text on a black background */
static unsigned char current_color = 0x0F;


/* Update the hardware cursor position */
static void fb_update_cursor(void)
{
    unsigned short position =
        cursor_y * FB_WIDTH + cursor_x;

    /* Send the high byte of the cursor position */
    outb(0x3D4, 14);
    outb(0x3D5, (unsigned char)(position >> 8));

    /* Send the low byte of the cursor position */
    outb(0x3D4, 15);
    outb(0x3D5, (unsigned char)(position & 0xFF));
}


/* Move the cursor to a specified column and row */
void fb_move(unsigned short x, unsigned short y)
{
    if (x >= FB_WIDTH || y >= FB_HEIGHT)
        return;

    cursor_x = x;
    cursor_y = y;

    fb_update_cursor();
}


/* Set the foreground and background colours */
void fb_set_color(unsigned char foreground,
                  unsigned char background)
{
    current_color =
        (unsigned char)(((background & 0x0F) << 4) |
                        (foreground & 0x0F));
}


/* Scroll the screen up by one row */
static void fb_scroll(void)
{
    unsigned int i;

    /* Copy each row upwards */
    for (i = 0; i < (FB_HEIGHT - 1) * FB_WIDTH * 2; i++)
    {
        framebuffer[i] = framebuffer[i + FB_WIDTH * 2];
    }

    /* Clear the final row */
    for (i = (FB_HEIGHT - 1) * FB_WIDTH * 2;
         i < FB_HEIGHT * FB_WIDTH * 2;
         i += 2)
    {
        framebuffer[i] = ' ';
        framebuffer[i + 1] = current_color;
    }

    cursor_y = FB_HEIGHT - 1;
}


/* Write a single character */
void fb_write_char(char character)
{
    unsigned int offset;

    if (character == '\n')
    {
        cursor_x = 0;
        cursor_y++;
    }
    else
    {
        offset = (cursor_y * FB_WIDTH + cursor_x) * 2;

        framebuffer[offset] = (unsigned char)character;
        framebuffer[offset + 1] = current_color;

        cursor_x++;

        if (cursor_x >= FB_WIDTH)
        {
            cursor_x = 0;
            cursor_y++;
        }
    }

    /* Scroll if the cursor moves beyond the screen */
    if (cursor_y >= FB_HEIGHT)
        fb_scroll();

    fb_update_cursor();
}



/* Delete the character immediately before the cursor */
void fb_backspace(void)
{
    unsigned int offset;

    /* Do not move backwards beyond the start of the screen */
    if (cursor_x == 0 && cursor_y == 0)
        return;

    /* Move the cursor one position backwards */
    if (cursor_x > 0)
    {
        cursor_x--;
    }
    else
    {
        cursor_y--;
        cursor_x = FB_WIDTH - 1;
    }

    /* Calculate the framebuffer position */
    offset = (cursor_y * FB_WIDTH + cursor_x) * 2;

    /* Replace the previous character with a blank space */
    framebuffer[offset] = ' ';
    framebuffer[offset + 1] = current_color;

    /* Update the visible hardware cursor */
    fb_update_cursor();
}


/* Write a string */
void fb_write_string(const char *string)
{
    while (*string)
    {
        fb_write_char(*string);
        string++;
    }
}


/* Write an integer, including negative values */
void fb_write_number(int number)
{
    char digits[11];
    unsigned int value;
    unsigned int count = 0;

    if (number < 0)
    {
        fb_write_char('-');
        value = (unsigned int)(-(number + 1)) + 1;
    }
    else
    {
        value = (unsigned int)number;
    }

    do
    {
        digits[count++] = '0' + (value % 10);
        value /= 10;
    }
    while (value > 0);

    while (count > 0)
    {
        fb_write_char(digits[--count]);
    }
}


/* Clear the framebuffer */
void fb_clear(void)
{
    unsigned int i;

    for (i = 0; i < FB_WIDTH * FB_HEIGHT * 2; i += 2)
    {
        framebuffer[i] = ' ';
        framebuffer[i + 1] = current_color;
    }

    cursor_x = 0;
    cursor_y = 0;

    fb_update_cursor();
}


#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

/* Move the screen cursor to a specific column and row */
void fb_move(unsigned short x, unsigned short y);

/* Set the foreground and background text colours */
void fb_set_color(unsigned char foreground, unsigned char background);

/* Write a single character at the current cursor position */
void fb_write_char(char character);

/* Delete the character immediately before the cursor */
void fb_backspace(void);

/* Write a string at the current cursor position */
void fb_write_string(const char *string);

/* Write an integer at the current cursor position */
void fb_write_number(int number);

/* Clear the screen and reset the cursor */
void fb_clear(void);

#endif

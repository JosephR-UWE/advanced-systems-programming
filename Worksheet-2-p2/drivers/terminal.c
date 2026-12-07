#include "terminal.h"
#include "framebuffer.h"
#include "types.h"
#include "input.h"

/* Maximum length of a command line, including the null terminator */
#define TERMINAL_BUFFER_SIZE 128

/*
 * A command function receives a pointer to its arguments.
 * For example, echo receives everything after the command name.
 */
typedef void (*command_function)(char *arguments);

/* Structure used to connect command names to their functions */
struct terminal_command
{
    const char *name;
    command_function function;
};

/* Compare two strings without using the standard C library */
static int string_equals(const char *first, const char *second)
{
    u32int i = 0;

    while (first[i] != '\0' && second[i] != '\0')
    {
        if (first[i] != second[i])
            return 0;

        i++;
    }

    return first[i] == '\0' && second[i] == '\0';
}

/* Display information about the available commands */
static void command_help(char *arguments)
{
    (void)arguments;

    fb_write_string("Available commands:");
    fb_write_char('\n');

    fb_write_string("help     - Display this help message");
    fb_write_char('\n');

    fb_write_string("echo     - Display the supplied text");
    fb_write_char('\n');

    fb_write_string("shutdown - Halt the operating system");
    fb_write_char('\n');
}

/* Display the text supplied after the echo command */
static void command_echo(char *arguments)
{
    fb_write_string(arguments);
    fb_write_char('\n');
}

/*
 * Halt the operating system.
 * Disable interrupts before repeatedly halting the CPU.
 */
static void command_shutdown(char *arguments)
{
    (void)arguments;

    fb_write_string("System halted.");
    fb_write_char('\n');

    __asm__ volatile ("cli");

    while (1)
    {
        __asm__ volatile ("hlt");
    }
}

/* Table containing the supported commands and their functions */
static struct terminal_command commands[] =
{
    {"help", command_help},
    {"echo", command_echo},
    {"shutdown", command_shutdown}
};

/* Number of entries in the command table */
#define COMMAND_COUNT (sizeof(commands) / sizeof(commands[0]))

/*
 * Remove leading spaces from the supplied text.
 * Return a pointer to the first non-space character.
 */
static char *skip_spaces(char *text)
{
    while (*text == ' ')
        text++;

    return text;
}

/*
 * Parse and execute a command.
 *
 * The first word is separated from the remaining arguments.
 * The command table is then searched for a matching function.
 */
static void execute_command(char *line)
{
    char *command_name;
    char *arguments;
    u32int i;

    /* Ignore leading spaces */
    line = skip_spaces(line);

    /* Empty input does not need to be processed */
    if (*line == '\0')
        return;

    /* The command name begins at the start of the line */
    command_name = line;

    /* Find the first space, which separates the command and arguments */
    while (*line != '\0' && *line != ' ')
        line++;

    /* Separate the command name from its arguments */
    if (*line == ' ')
    {
        *line = '\0';
        line++;
    }

    /* Skip spaces before the arguments */
    arguments = skip_spaces(line);

    /* Search the command table */
    for (i = 0; i < COMMAND_COUNT; i++)
    {
        if (string_equals(command_name, commands[i].name))
        {
            commands[i].function(arguments);
            return;
        }
    }

    /* Display an error if the command was not recognised */
    fb_write_string("Unknown command: ");
    fb_write_string(command_name);
    fb_write_char('\n');

    fb_write_string("Type 'help' to see available commands.");
    fb_write_char('\n');
}

/*
 * Main terminal loop.
 *
 * Display a prompt, receive a complete line, and execute it.
 * Repeat until the shutdown command halts the CPU.
 */
void terminal_run(void)
{
    char input_line[TERMINAL_BUFFER_SIZE];

    while (1)
    {
        /* Display the terminal prompt */
        fb_write_string("myos> ");

        /* Read a complete line from the keyboard input buffer */
        readline(input_line, TERMINAL_BUFFER_SIZE);

        /* Process the command entered by the user */
        execute_command(input_line);
    }
}

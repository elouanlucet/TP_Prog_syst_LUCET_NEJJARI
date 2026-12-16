#include "welcome_message.h"

#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include <sys/wait.h>

void display_welcome_prompt(void)
{
    write(STDOUT_FILENO, WELCOME_PROMPT, strlen(WELCOME_PROMPT));
}

void display_first_prompt(void)
{
    write(STDOUT_FILENO, FIRST_PROMPT, strlen(FIRST_PROMPT));
}

/* Build the prompt with the return code and execution time */
static void write_return(char *message, int code, int time)
{
    char code_string[CODE_MAX_SIZE];

    /* Convert the numerical code into a string */
    snprintf(code_string, CODE_MAX_SIZE, "%d", code);

    /* Append information without exceeding the buffer size */
    strncat(message, code_string,
            MESSAGE_MAX_SIZE - strnlen(message, MESSAGE_MAX_SIZE) - 1);

    strncat(message, "|",
            MESSAGE_MAX_SIZE - strnlen(message, MESSAGE_MAX_SIZE) - 1);

    snprintf(code_string, CODE_MAX_SIZE, "%d", time);

    strncat(message, code_string,
            MESSAGE_MAX_SIZE - strnlen(message, MESSAGE_MAX_SIZE) - 1);

    strncat(message, "ms] % ",
            MESSAGE_MAX_SIZE - strnlen(message, MESSAGE_MAX_SIZE) - 1);

    write(STDOUT_FILENO, message, strnlen(message, MESSAGE_MAX_SIZE));
}

/* Select the prompt according to the process termination status */
void display_status_prompt(int status, int execution_time)
{
    char message_out[MESSAGE_MAX_SIZE];

    /* Normal process termination */
    if (WIFEXITED(status))
    {
        strncpy(message_out, EXIT_PROMPT, MESSAGE_MAX_SIZE - 1);
        message_out[MESSAGE_MAX_SIZE - 1] = '\0';

        write_return(message_out, WEXITSTATUS(status), execution_time);
    }

    /* Process termination caused by a signal */
    else if (WIFSIGNALED(status))
    {
        strncpy(message_out, SIGN_PROMPT, MESSAGE_MAX_SIZE - 1);
        message_out[MESSAGE_MAX_SIZE - 1] = '\0';

        write_return(message_out, WTERMSIG(status), execution_time);
    }

    else
    {
        display_first_prompt();
    }
}
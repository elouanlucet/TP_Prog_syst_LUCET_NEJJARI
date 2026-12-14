#include "welcome_message.h"

#include <unistd.h>
#include <string.h>

void display_welcome_prompt(void)
{
    write(STDOUT_FILENO, WELCOME_PROMPT, strlen(WELCOME_PROMPT));
}

void display_first_prompt(void)
{
    write(STDOUT_FILENO, FIRST_PROMPT, strlen(FIRST_PROMPT));
}

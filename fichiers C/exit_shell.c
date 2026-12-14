#include <unistd.h>
#include <string.h>
#include "exit_shell.h"



void display_goodbye_message(void)
{
    write(STDOUT_FILENO, GOODBYE_MESSAGE, strlen(GOODBYE_MESSAGE));
}


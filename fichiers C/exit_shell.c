#include "exit_shell.h"

#include <unistd.h>
#include <string.h>

/* Display the goodbye message when closing the shell */
void display_goodbye_message(void)
{
    write(STDOUT_FILENO, GOODBYE_MESSAGE, strlen(GOODBYE_MESSAGE));
}
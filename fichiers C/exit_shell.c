#include "exit_shell.h"

#include <unistd.h>
#include <string.h>

/* Affichage du message lors de la fermeture du shell */
void display_goodbye_message(void)
{
    write(STDOUT_FILENO, GOODBYE_MESSAGE, strlen(GOODBYE_MESSAGE));
}

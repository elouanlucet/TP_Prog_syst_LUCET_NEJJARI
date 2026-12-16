#include "welcome_message.h"
#include "command.h"

int main(void)
{
    char buffer_command[COMMAND_LENGTH];
    ssize_t command_size;

    display_welcome_prompt();
    display_first_prompt();

    /* Boucle principale du shell : lecture puis execution de la commande */
    while (1)
    {
        command_size = read_new_command(buffer_command);
        execute_command(buffer_command, command_size);
    }

    return 0;
}

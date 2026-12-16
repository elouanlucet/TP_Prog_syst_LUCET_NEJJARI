#include "welcome_message.h"
#include "command.h"
#include "exit_shell.h"

int main(void)
{
    char buffer_command[COMMAND_LENGTH];
    int status = -1;

    display_welcome_prompt();

    while (1) {
        display_first_prompt();

        if (status == -1) {
                   display_first_prompt();
               }
               else {
                   display_status_prompt(status);
               }

               if (read_new_command(buffer_command) <= 0)
                   break;

               if (buffer_command[0] != '\0') {
                   if (execute_command(buffer_command, &status) == 0)
                       break;
               }
           }



    display_goodbye_message();

    return 0;
}

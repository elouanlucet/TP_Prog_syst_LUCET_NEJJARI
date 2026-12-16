#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include "command.h"
#include <string.h>

int read_new_command(char *buffer_command)
{
    ssize_t total_read_byte;

    total_read_byte = read(STDIN_FILENO, buffer_command,
                           COMMAND_LENGTH - 1);

    if (total_read_byte == -1)
    {
        perror("Error reading command line");
        exit(EXIT_FAILURE);
    }

    if (total_read_byte == 0)
           return 0;

       buffer_command[total_read_byte] = '\0';

       if (buffer_command[total_read_byte - 1] == '\n')
           buffer_command[total_read_byte - 1] = '\0';

       return 1;
   }

int execute_command(char *buffer_command, int *status) {
    if (strncmp(buffer_command, EXIT_COMMAND, sizeof(EXIT_COMMAND)) == 0)
    {
        return 0;
    }

    pid_t pid = fork();

    if (pid > 0)
    {
    	if (wait(status) == -1) {
    	    	perror("Error waiting for process");
    	        *status = -1;
    		}

    }
    else if (pid == 0) {
        execlp(buffer_command, buffer_command, (char *)NULL);
        _exit(EXIT_FAILURE);
    }
    else {
       perror("Error creating process");
       }

    return 1;
}

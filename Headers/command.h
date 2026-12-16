#ifndef HEADERS_COMMAND_H_
#define HEADERS_COMMAND_H_

#include <sys/types.h>

#define COMMAND_LENGTH 128
#define EXIT_COMMAND "exit"

/* Maximum size of the argument array */
#define MAX_ARGS 32

/* Read a command from standard input */
ssize_t read_new_command(char *buffer_command);

/* Execute a command and handle shell termination */
void execute_command(char *buffer_command, ssize_t command_size);

#endif
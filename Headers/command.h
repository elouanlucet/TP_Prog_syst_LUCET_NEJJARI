#ifndef HEADERS_COMMAND_H_
#define HEADERS_COMMAND_H_

#define COMMAND_LENGTH 128
#define EXIT_COMMAND "exit"

int read_new_command(char *buffer_command);
int execute_command(char *buffer_command, int *status);


#endif

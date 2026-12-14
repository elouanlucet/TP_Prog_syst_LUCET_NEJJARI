#ifndef HEADERS_COMMAND_H_
#define HEADERS_COMMAND_H_

#define COMMAND_LENGTH 128

int read_new_command(char *buffer_command);
void execute_command(char *buffer_command);

#endif

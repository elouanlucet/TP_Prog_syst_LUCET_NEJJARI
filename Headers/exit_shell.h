#ifndef HEADERS_EXIT_SHELL_H_
#define HEADERS_EXIT_SHELL_H_

#define EXIT_COMMAND "exit"
#define GOODBYE_MESSAGE "Bye bye...\n"

int is_exit_command(const char *buffer_command);
void display_goodbye_message(void);

#endif

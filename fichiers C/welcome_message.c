#include "welcome_message.h"

#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include <sys/wait.h>

void display_welcome_prompt(void) {
    write(STDOUT_FILENO, WELCOME_PROMPT, strlen(WELCOME_PROMPT));
}

void display_first_prompt(void) {
    write(STDOUT_FILENO, FIRST_PROMPT, strlen(FIRST_PROMPT));
}

void display_status_prompt(int status) {

    char buffer_prompt[64];

    if (WIFEXITED(status)) {
        snprintf(buffer_prompt, sizeof(buffer_prompt),
                 "enseash [exit:%d] %% ", WEXITSTATUS(status));
    }
    else if (WIFSIGNALED(status)) {
    	snprintf(buffer_prompt, sizeof(buffer_prompt),
    			 "enseash [sign:%d] %% ", WTERMSIG(status));
    }
    else {
    	display_first_prompt();
    	return;
    }

       write(STDOUT_FILENO, buffer_prompt, strlen(buffer_prompt));
}

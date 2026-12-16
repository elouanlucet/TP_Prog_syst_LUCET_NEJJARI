#ifndef HEADERS_WELCOME_MESSAGE_H_
#define HEADERS_WELCOME_MESSAGE_H_

#define WELCOME_PROMPT "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n"
#define FIRST_PROMPT "enseash % "

void display_welcome_prompt(void);
void display_first_prompt(void);
void display_status_prompt(int status);

#endif

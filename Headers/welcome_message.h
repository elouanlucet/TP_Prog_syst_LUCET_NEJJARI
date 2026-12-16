#ifndef HEADERS_WELCOME_MESSAGE_H_
#define HEADERS_WELCOME_MESSAGE_H_

/* Messages et formats des differents prompts du shell */
#define WELCOME_PROMPT "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n"

#define FIRST_PROMPT "enseash % "
#define EXIT_PROMPT "enseash [exit:"
#define SIGN_PROMPT "enseash [sign:"

/* Taille maximale des buffers utilises pour construire le prompt */
#define MESSAGE_MAX_SIZE 64
#define CODE_MAX_SIZE 32

void display_welcome_prompt(void);
void display_first_prompt(void);
void display_status_prompt(int status, int execution_time);

#endif

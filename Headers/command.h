#ifndef HEADERS_COMMAND_H_
#define HEADERS_COMMAND_H_

#include <sys/types.h>

#define COMMAND_LENGTH 128
#define EXIT_COMMAND "exit"

/* Taille maximale du tableau d'arguments */
#define MAX_ARGS 32

/* Lecture de la commande saisie sur l'entree standard */
ssize_t read_new_command(char *buffer_command);

/* Execution d'une commande et gestion de la sortie du shell */
void execute_command(char *buffer_command, ssize_t command_size);

#endif

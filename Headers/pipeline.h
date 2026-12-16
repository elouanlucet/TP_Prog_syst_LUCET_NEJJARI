#ifndef HEADERS_PIPELINE_H_
#define HEADERS_PIPELINE_H_

/* Execution d'un pipe et recuperation du statut de terminaison */
int execute_pipe(char *args_left[], char *args_right[], int *status);

#endif

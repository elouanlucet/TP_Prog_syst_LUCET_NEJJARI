#ifndef HEADERS_PIPELINE_H_
#define HEADERS_PIPELINE_H_

/* Execute a pipeline and retrieve its termination status */
int execute_pipe(char *args_left[], char *args_right[], int *status);

#endif
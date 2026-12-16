#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>

#include "redirection.h"

/* Configuration des redirections d'entree et de sortie */
void setup_redirection(char *args[])
{
    int i = 0;

    while (args[i] != NULL)
        {
            /* Verification de la presence d'un nom de fichier */
            if ((strcmp(args[i], "<") == 0 ||
                 strcmp(args[i], ">") == 0) &&
                 args[i + 1] == NULL)
            {
                write(STDERR_FILENO, "Missing file\n",
                      sizeof("Missing file\n") - 1);

                _exit(EXIT_FAILURE);
            }

            /* Redirection de l'entree standard vers un fichier */
            if (strncmp(args[i], "<", 2) == 0 &&
                args[i + 1] != NULL)
            {
                int fd_in = open(args[i + 1], O_RDONLY);

                if (fd_in < 0)
                {
                    perror("Error opening input file");
                    _exit(EXIT_FAILURE);
                }
                if (dup2(fd_in, STDIN_FILENO) == -1)
                {
                    perror("Error redirecting input");
                    _exit(EXIT_FAILURE);
                }

                if (fd_in != STDIN_FILENO)
                {
                    close(fd_in);
                }

                /* Suppression de l'operateur et du nom du fichier */
                int j = i;

                while (args[j + 2] != NULL)
                {
                    args[j] = args[j + 2];
                    j++;
                }

                args[j] = NULL;
            }

            /* Redirection de la sortie standard vers un fichier */
            else if (strncmp(args[i], ">", 2) == 0 &&
                     args[i + 1] != NULL)
            {
                int fd_out = open(args[i + 1],
                                  O_WRONLY | O_CREAT | O_TRUNC,
                                  0644);

                if (fd_out < 0)
                {
                    perror("Error opening output file");
                    _exit(EXIT_FAILURE);
                }

                if (dup2(fd_out, STDOUT_FILENO) == -1)
                {
                    perror("Error redirecting output");
                    _exit(EXIT_FAILURE);
                }

                if (fd_out != STDOUT_FILENO)
                {
                    close(fd_out);
                }

                /* Suppression de l'operateur et du nom du fichier */
                int j = i;

                while (args[j + 2] != NULL) {
                	args[j] = args[j + 2];
                	j++;
                }

                args[j] = NULL;
            }

            else {
            	i++;
            }
        }
 }

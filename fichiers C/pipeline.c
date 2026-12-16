#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>

#include "pipeline.h"
#include "redirection.h"

/* Execution de deux commandes reliees par un pipe */
int execute_pipe(char *args_left[], char *args_right[], int *status)
{
    int fd[2];

    /* Creation du canal de communication */
    if (pipe(fd) == -1)
    {
        perror("Error creating pipe");
        return -1;
    }

    pid_t pid_left = fork();

    if (pid_left == -1)
    {
        perror("Error creating first process");
        close(fd[0]);
        close(fd[1]);
        return -1;
    }

    /* Premier processus fils : ecriture dans le pipe */
    if (pid_left == 0)
    {
        if (dup2(fd[1], STDOUT_FILENO) == -1)
        {
            perror("Error redirecting pipe output");
            _exit(EXIT_FAILURE);
        }

        /* Fermeture des descripteurs devenus inutiles */
        close(fd[0]);
        close(fd[1]);

        setup_redirection(args_left);

        if (args_left[0] != NULL)
        {
            execvp(args_left[0], args_left);
        }

        _exit(EXIT_FAILURE);
    }

    pid_t pid_right = fork();

    if (pid_right == -1)
    {
        perror("Error creating second process");
        close(fd[0]);
        close(fd[1]);
        waitpid(pid_left, NULL, 0);
        return -1;
    }

    /* Deuxieme processus fils : lecture depuis le pipe */
    if (pid_right == 0)
    {
        if (dup2(fd[0], STDIN_FILENO) == -1)
        {
            perror("Error redirecting pipe input");
            _exit(EXIT_FAILURE);
        }

        close(fd[0]);
        close(fd[1]);

        setup_redirection(args_right);

        if (args_right[0] != NULL)
        {
            execvp(args_right[0], args_right);
        }

        _exit(EXIT_FAILURE);
    }

    /* Le processus pere n'utilise aucune extremite du pipe */
    close(fd[0]);
    close(fd[1]);

    /* Attente des deux fils et recuperation du statut du dernier */
    pid_t wait_left = waitpid(pid_left, NULL, 0);
    pid_t wait_right = waitpid(pid_right, status, 0);

    if (wait_left == -1 || wait_right == -1)
    {
        perror("Error waiting for processes");
        return -1;
    }

    return 0;
}
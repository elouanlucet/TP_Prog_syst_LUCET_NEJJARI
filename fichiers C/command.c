#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <string.h>
#include <time.h>

#include "command.h"
#include "welcome_message.h"
#include "exit_shell.h"
#include "redirection.h"
#include "pipeline.h"

ssize_t read_new_command(char *buffer_command)
{
    ssize_t command_size;

    command_size = read(STDIN_FILENO, buffer_command,
                        COMMAND_LENGTH - 1);

    if (command_size == -1)
    {
        perror("Error reading command line");
        exit(EXIT_FAILURE);
    }

    /* Transformation de la commande en chaine de caracteres */
    if (command_size > 0)
    {
        buffer_command[command_size] = '\0';

        if (buffer_command[command_size - 1] == '\n')
        {
            buffer_command[command_size - 1] = '\0';
        }
    }

    return command_size;
}

/* Separation de la commande et de ses arguments */
static int split_command(char *buffer, char *args[], int max_args)
{
    int argc_count = 0;
    char *saveptr = NULL;

    char *token = strtok_r(buffer, " \t", &saveptr);

    while (token != NULL && argc_count < max_args - 1)
    {
        args[argc_count] = token;
        argc_count++;

        token = strtok_r(NULL, " \t", &saveptr);
    }

    /* Le tableau transmis a execvp doit se terminer par NULL */
    args[argc_count] = NULL;

    return argc_count;
}

/* Calcul de la duree d'execution en millisecondes */
static int calculate_time(struct timespec start, struct timespec end)
{
    long time_sec = end.tv_sec - start.tv_sec;
    long time_nsec = end.tv_nsec - start.tv_nsec;

    /* Correction lorsque la difference de nanosecondes est negative */
    if (time_nsec < 0)
    {
        time_sec--;
        time_nsec += 1000000000L;
    }

    int total_time = time_sec * 1000 + time_nsec / 1000000;

    return total_time;
}

void execute_command(char *buffer_command, ssize_t command_size)
{
    /* Gestion de la sortie du shell avec exit ou Ctrl+D */
    if (command_size <= 0 ||
        strncmp(buffer_command, EXIT_COMMAND, sizeof(EXIT_COMMAND)) == 0)
    {
        display_goodbye_message();
        exit(EXIT_SUCCESS);
    }

    /* Une commande vide ne necessite pas la creation d'un processus */
    if (buffer_command[0] == '\0')
    {
        display_first_prompt();
        return;
    }

    /* Construction du tableau contenant le programme et ses arguments */
    char *args[MAX_ARGS];

    int argc_count = split_command(buffer_command, args, MAX_ARGS);

    if (argc_count == 0)
    {
        display_first_prompt();
        return;
    }

    /* Recherche de l'operateur pipe */
    int pipe_index = -1;

    for (int i = 0; i < argc_count; i++)
    {
        if (strcmp(args[i], "|") == 0)
        {
            if (pipe_index != -1)
            {
                write(STDERR_FILENO, "Only one pipe supported\n",
                      sizeof("Only one pipe supported\n") - 1);

                display_first_prompt();
                return;
            }

            pipe_index = i;
        }
    }

    /* Execution des deux commandes reliees par le pipe */
    if (pipe_index != -1)
    {
        if (pipe_index == 0 || pipe_index == argc_count - 1)
        {
            write(STDERR_FILENO, "Invalid pipe command\n",
                  sizeof("Invalid pipe command\n") - 1);

            display_first_prompt();
            return;
        }

        /* Separation du tableau en deux commandes independantes */
        args[pipe_index] = NULL;

        char **args_left = args;
        char **args_right = &args[pipe_index + 1];

        int pipe_status;

        struct timespec pipe_start;
        struct timespec pipe_end;

        /* Mesure de la duree totale du pipe */
        if (clock_gettime(CLOCK_MONOTONIC, &pipe_start) == -1)
        {
            perror("Error getting start time");
            exit(EXIT_FAILURE);
        }

        if (execute_pipe(args_left, args_right, &pipe_status) == -1)
        {
            display_first_prompt();
            return;
        }

        if (clock_gettime(CLOCK_MONOTONIC, &pipe_end) == -1)
        {
            perror("Error getting end time");
            exit(EXIT_FAILURE);
        }

        int execution_time = calculate_time(pipe_start, pipe_end);

        display_status_prompt(pipe_status, execution_time);

        return;
    }

    /* Execution classique d'une commande sans pipe */
    pid_t pid = fork();
    int status;

    struct timespec start_time;
    struct timespec end_time;

    /* Processus pere : attente du fils et mesure de la duree */
    if (pid > 0)
    {
        if (clock_gettime(CLOCK_MONOTONIC, &start_time) == -1)
        {
            perror("Error getting start time");
            exit(EXIT_FAILURE);
        }

        if (wait(&status) == -1)
        {
            perror("Error waiting for process");
            exit(EXIT_FAILURE);
        }

        if (clock_gettime(CLOCK_MONOTONIC, &end_time) == -1)
        {
            perror("Error getting end time");
            exit(EXIT_FAILURE);
        }

        int execution_time = calculate_time(start_time, end_time);

        display_status_prompt(status, execution_time);
    }

    /* Processus fils : redirections puis execution de la commande */
    else if (pid == 0)
    {
        setup_redirection(args);

        if (args[0] == NULL)
        {
            _exit(EXIT_FAILURE);
        }

        execvp(args[0], args);

        /* Cette instruction est atteinte uniquement si execvp echoue */
        _exit(EXIT_FAILURE);
    }

    else
    {
        perror("Error creating process");
        display_first_prompt();
    }
}
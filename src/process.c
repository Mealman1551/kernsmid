#include "process.h"

#include <errno.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

bool process_run_in_directory(char *const arguments[], const char *directory)
{
    fflush(NULL);

    pid_t child = fork();

    if (child < 0) {
        perror("fork");
        return false;
    }

    if (child == 0) {
        if (directory != NULL && chdir(directory) != 0) {
            perror(directory);
            _exit(127);
        }

        execvp(arguments[0], arguments);
        perror(arguments[0]);
        _exit(127);
    }

    int status;

    while (waitpid(child, &status, 0) < 0) {
        if (errno != EINTR) {
            perror("waitpid");
            return false;
        }
    }

    return WIFEXITED(status) && WEXITSTATUS(status) == 0;
}

bool process_run(char *const arguments[])
{
    return process_run_in_directory(arguments, NULL);
}

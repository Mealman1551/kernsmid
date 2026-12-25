#include "extract.h"

#include <errno.h>
#include <stdio.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

bool extract_tarball(const char *archive, const char *destination)
{
    if (mkdir(destination, 0755) != 0 && errno != EEXIST) {
        perror(destination);
        return false;
    }

    pid_t child = fork();

    if (child < 0) {
        perror("fork");
        return false;
    }

    if (child == 0) {
        char *const arguments[] = {
            "tar",
            "--force-local",
            "-xf", (char *)archive,
            "-C", (char *)destination,
            NULL
        };

        execvp("tar", arguments);
        perror("tar");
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
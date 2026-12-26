#include "extract.h"

#include <errno.h>
#include <stdio.h>
#include <sys/stat.h>

#include "process.h"

bool extract_tarball(const char *archive, const char *destination)
{
    if (mkdir(destination, 0755) != 0 && errno != EEXIST) {
        perror(destination);
        return false;
    }

    char *const arguments[] = {
        "tar",
        "--force-local",
        "-xf", (char *)archive,
        "-C", (char *)destination,
        NULL
    };

    return process_run(arguments);
}

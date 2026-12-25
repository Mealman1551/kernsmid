#include "backend_apt.h"

#include <stdio.h>

#include "process.h"

static bool confirm(void)
{
    char answer[16];

    printf("Installeren? [j/N] ");
    fflush(stdout);

    if (fgets(answer, sizeof answer, stdin) == NULL) {
        return false;
    }

    return answer[0] == 'j' || answer[0] == 'J';
}

bool apt_install_dependencies(void)
{
    char *const arguments[] = {
        "pkexec", "/usr/bin/apt-get", "install", "-y",
        "build-essential", "bc", "bison", "flex",
        "libssl-dev", "libelf-dev", "libdw-dev", "libncurses-dev",
        "dwarves", "debhelper", "rsync", "cpio", "kmod", "python3", "xz-utils",
        NULL
    };

    printf("Deze pakketten zijn nodig:\n");

    for (size_t i = 4; arguments[i] != NULL; i++) {
        printf("  %s\n", arguments[i]);
    }

    if (!confirm()) {
        return false;
    }

    return process_run(arguments);
}

#include "backend_arch.h"

#include <stdio.h>

#include "process.h"

static bool confirm(void)
{
    char answer[16];

    printf("Install? [y/N] ");
    fflush(stdout);

    if (fgets(answer, sizeof answer, stdin) == NULL) {
        return false;
    }

    return answer[0] == 'y' || answer[0] == 'Y';
}

bool arch_install_dependencies(void)
{
    char *const package_arguments[] = {
        "pacman", "-S", "--needed", "--noconfirm",
        "base-devel", "bc", "bison", "cpio", "flex", "gettext",
        "inetutils", "kmod", "libelf", "ncurses", "openssl",
        "pahole", "perl", "python", "rsync", "xz",
        NULL
    };

    printf("These packages are required:\n");

    for (size_t i = 4; package_arguments[i] != NULL; i++) {
        printf("  %s\n", package_arguments[i]);
    }

    if (!confirm()) {
        return false;
    }

    char *const pkexec_arguments[] = {
        "pkexec", "/usr/bin/pacman", "-S", "--needed", "--noconfirm",
        "base-devel", "bc", "bison", "cpio", "flex", "gettext",
        "inetutils", "kmod", "libelf", "ncurses", "openssl",
        "pahole", "perl", "python", "rsync", "xz",
        NULL
    };

    if (process_run(pkexec_arguments)) {
        return true;
    }

    char *const sudo_arguments[] = {
        "sudo", "/usr/bin/pacman", "-S", "--needed", "--noconfirm",
        "base-devel", "bc", "bison", "cpio", "flex", "gettext",
        "inetutils", "kmod", "libelf", "ncurses", "openssl",
        "pahole", "perl", "python", "rsync", "xz",
        NULL
    };

    return process_run(sudo_arguments);
}

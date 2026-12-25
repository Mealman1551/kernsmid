#include "backend_rpm.h"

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

bool rpm_install_dependencies(void)
{
    char *const package_arguments[] = {
        "dnf", "install", "-y",
        "@development-tools", "gcc", "make", "bc", "bison", "flex",
        "openssl-devel", "elfutils-libelf-devel", "elfutils-devel",
        "ncurses-devel", "rpm-build", "rsync", "cpio", "kmod", "dwarves",
        "python3", "python3-devel", "perl", "perl-devel", "m4",
        NULL
    };

    printf("These packages are required:\n");

    for (size_t i = 3; package_arguments[i] != NULL; i++) {
        printf("  %s\n", package_arguments[i]);
    }

    if (!confirm()) {
        return false;
    }

    char *const pkexec_arguments[] = {
        "pkexec", "dnf", "install", "-y",
        "@development-tools", "gcc", "make", "bc", "bison", "flex",
        "openssl-devel", "elfutils-libelf-devel", "elfutils-devel",
        "ncurses-devel", "rpm-build", "rsync", "cpio", "kmod", "dwarves",
        "python3", "python3-devel", "perl", "perl-devel", "m4",
        NULL
    };

    if (process_run(pkexec_arguments)) {
        return true;
    }

    char *const sudo_arguments[] = {
        "sudo", "dnf", "install", "-y",
        "@development-tools", "gcc", "make", "bc", "bison", "flex",
        "openssl-devel", "elfutils-libelf-devel", "elfutils-devel",
        "ncurses-devel", "rpm-build", "rsync", "cpio", "kmod", "dwarves",
        "python3", "python3-devel", "perl", "perl-devel", "m4",
        NULL
    };

    return process_run(sudo_arguments);
}

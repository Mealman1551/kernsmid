#include "build.h"

#include <stdio.h>
#include <unistd.h>

#include "process.h"

static const char *package_target(enum distro_family family)
{
    switch (family) {
        case DISTRO_DEBIAN:
            return "bindeb-pkg";
        case DISTRO_FEDORA:
            return "binrpm-pkg";
        case DISTRO_ARCH:
            return "pacman-pkg";
        case DISTRO_UNKNOWN:
            break;
    }

    return NULL;
}

bool build_kernel(const char *source_dir, enum distro_family family)
{
    const char *target = package_target(family);

    if (target == NULL) {
        return false;
    }

    long processors = sysconf(_SC_NPROCESSORS_ONLN);

    if (processors < 1) {
        processors = 1;
    }

    char jobs[32];
    snprintf(jobs, sizeof jobs, "-j%ld", processors);

    char *const arguments[] = {
        "make", jobs, (char *)target,
        NULL
    };

    return process_run_in_directory(arguments, source_dir);
}

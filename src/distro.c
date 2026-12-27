#include "distro.h"

#include <stdio.h>
#include <string.h>

static enum distro_family family_from_id(const char *id)
{
    if (strcmp(id, "debian") == 0 ||
        strcmp(id, "ubuntu") == 0 ||
        strcmp(id, "linuxmint") == 0 ||
        strcmp(id, "mint") == 0) {
        return DISTRO_DEBIAN;
    }

    if (strcmp(id, "fedora") == 0 ||
        strcmp(id, "rhel") == 0 ||
        strcmp(id, "rocky") == 0 ||
        strcmp(id, "almalinux") == 0 ||
        strcmp(id, "centos") == 0) {
        return DISTRO_FEDORA;
    }

    if (strcmp(id, "arch") == 0 ||
        strcmp(id, "manjaro") == 0 ||
        strcmp(id, "endeavouros") == 0 ||
        strcmp(id, "artix") == 0 ||
        strcmp(id, "cachyos") == 0) {
        return DISTRO_ARCH;
    }

    return DISTRO_UNKNOWN;
}

enum distro_family distro_detect(const char *os_release_path)
{
    FILE *file = fopen(os_release_path, "r");

    if (file == NULL) {
        perror(os_release_path);
        return DISTRO_UNKNOWN;
    }

    char line[256];
    enum distro_family family = DISTRO_UNKNOWN;

    while (family == DISTRO_UNKNOWN && fgets(line, sizeof line, file) != NULL) {
        if (strncmp(line, "ID=", 3) != 0 && strncmp(line, "ID_LIKE=", 8) != 0) {
            continue;
        }

        char *value = strchr(line, '=') + 1;
        char *state = NULL;
        char *word = strtok_r(value, " \"'\n", &state);

        while (family == DISTRO_UNKNOWN && word != NULL) {
            family = family_from_id(word);
            word = strtok_r(NULL, " \"'\n", &state);
        }
    }

    fclose(file);
    return family;
}

const char *distro_name(enum distro_family family)
{
    switch (family) {
    case DISTRO_DEBIAN:
        return "Debian";
    case DISTRO_FEDORA:
        return "Fedora/RHEL";
    case DISTRO_ARCH:
        return "Arch";
    case DISTRO_UNKNOWN:
        break;
    }

    return "Unknown";
}
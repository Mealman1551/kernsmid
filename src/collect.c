#include "collect.h"

#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/utsname.h>

#define PATH_SIZE 4096

static int move_packages(const char *from, const char *marker, const char *destination)
{
    DIR *directory = opendir(from);

    if (directory == NULL) {
        perror(from);
        return -1;
    }

    int moved = 0;
    struct dirent *entry;

    while ((entry = readdir(directory)) != NULL) {
        if (strstr(entry->d_name, marker) == NULL) {
            continue;
        }

        char old_path[PATH_SIZE];
        char new_path[PATH_SIZE];
        int old_length = snprintf(old_path, sizeof old_path, "%s/%s", from, entry->d_name);
        int new_length = snprintf(new_path, sizeof new_path, "%s/%s", destination, entry->d_name);

        if (old_length < 0 || (size_t)old_length >= sizeof old_path ||
            new_length < 0 || (size_t)new_length >= sizeof new_path) {
            fprintf(stderr, "Path is too long\n");
            closedir(directory);
            return -1;
        }

        if (rename(old_path, new_path) != 0) {
            perror(old_path);
            closedir(directory);
            return -1;
        }

        printf("  %s\n", new_path);
        moved++;
    }

    closedir(directory);
    return moved;
}

bool collect_packages(const char *source_dir, enum distro_family family, const char *destination)
{
    if (mkdir(destination, 0755) != 0 && errno != EEXIST) {
        perror(destination);
        return false;
    }

    if (family == DISTRO_DEBIAN) {
        return move_packages("work", ".deb", destination) > 0;
    }

    if (family == DISTRO_ARCH) {
        return move_packages(source_dir, ".pkg.tar", destination) > 0;
    }

    struct utsname system_info;

    if (uname(&system_info) != 0) {
        perror("uname");
        return false;
    }

    char rpm_dir[PATH_SIZE];
    int length = snprintf(rpm_dir, sizeof rpm_dir, "%s/rpmbuild/RPMS/%s",
                          source_dir, system_info.machine);

    if (length < 0 || (size_t)length >= sizeof rpm_dir) {
        fprintf(stderr, "Path is too long\n");
        return false;
    }

    return move_packages(rpm_dir, ".rpm", destination) > 0;
}
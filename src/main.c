#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "backend_apt.h"
#include "backend_arch.h"
#include "backend_rpm.h"
#include "build.h"
#include "configure.h"
#include "distro.h"
#include "extract.h"
#include "collect.h"

static bool has_suffix(const char *text, const char *suffix)
{
    size_t text_length = strlen(text);
    size_t suffix_length = strlen(suffix);

    if (text_length < suffix_length) {
        return false;
    }

    return strcmp(text + text_length - suffix_length, suffix) == 0;
}

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <linux-source.tar.xz>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *path = argv[1];
    struct stat info;

    if (stat(path, &info) != 0) {
        perror(path);
        return EXIT_FAILURE;
    }

    if (!S_ISREG(info.st_mode)) {
        fprintf(stderr, "%s is not a regular file\n", path);
        return EXIT_FAILURE;
    }

    if (!has_suffix(path, ".tar.xz")) {
        fprintf(stderr, "%s is not a .tar.xz file\n", path);
        return EXIT_FAILURE;
    }

    printf("Found: %s (%lld bytes)\n", path, (long long)info.st_size);
    enum distro_family family = distro_detect("/etc/os-release");

    if (family == DISTRO_UNKNOWN) {
        fprintf(stderr, "This distribution is not supported\n");
        return EXIT_FAILURE;
    }

    printf("Distribution: %s\n", distro_name(family));
    if (family == DISTRO_DEBIAN && !apt_install_dependencies()) {
        fprintf(stderr, "Dependencies were not installed\n");
        return EXIT_FAILURE;
    }
    if (family == DISTRO_FEDORA && !rpm_install_dependencies()) {
        fprintf(stderr, "Dependencies were not installed\n");
        return EXIT_FAILURE;
    }
    if (family == DISTRO_ARCH && !arch_install_dependencies()) {
        fprintf(stderr, "Dependencies were not installed\n");
        return EXIT_FAILURE;
    }
    if (!extract_tarball(path, "work")) {
        fprintf(stderr, "Failed to extract %s\n", path);
        return EXIT_FAILURE;
    }

    printf("Extracted to work/\n");
    const char *slash = strrchr(path, '/');
    const char *file_name = slash == NULL ? path : slash + 1;
    int name_length = (int)(strlen(file_name) - strlen(".tar.xz"));
    char source_dir[4096];
    int length = snprintf(source_dir, sizeof source_dir, "work/%.*s", name_length, file_name);

    if (length < 0 || (size_t)length >= sizeof source_dir) {
        fprintf(stderr, "Path is too long\n");
        return EXIT_FAILURE;
    }

    if (!configure_kernel(source_dir)) {
        fprintf(stderr, "Failed to configure %s\n", source_dir);
        return EXIT_FAILURE;
    }

    printf("Configured: %s\n", source_dir);
    if (!build_kernel(source_dir, family)) {
        fprintf(stderr, "Failed to compile %s\n", source_dir);
        return EXIT_FAILURE;
    }

        if (!collect_packages(source_dir, family, "kernel")) {
        fprintf(stderr, "Failed to collect packages\n");
        return EXIT_FAILURE;
    }

    printf("Done. Packages are located in kernel/\n");
    return EXIT_SUCCESS;
}

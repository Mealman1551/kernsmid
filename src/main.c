#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "backend_apt.h"
#include "build.h"
#include "configure.h"
#include "distro.h"
#include "extract.h"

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
        fprintf(stderr, "Gebruik: %s <linux-bron.tar.xz>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *path = argv[1];
    struct stat info;

    if (stat(path, &info) != 0) {
        perror(path);
        return EXIT_FAILURE;
    }

    if (!S_ISREG(info.st_mode)) {
        fprintf(stderr, "%s is geen gewoon bestand\n", path);
        return EXIT_FAILURE;
    }

    if (!has_suffix(path, ".tar.xz")) {
        fprintf(stderr, "%s is geen .tar.xz-bestand\n", path);
        return EXIT_FAILURE;
    }

    printf("Gevonden: %s (%lld bytes)\n", path, (long long)info.st_size);
    enum distro_family family = distro_detect("/etc/os-release");

    if (family == DISTRO_UNKNOWN) {
        fprintf(stderr, "Deze distributie wordt niet ondersteund\n");
        return EXIT_FAILURE;
    }

    printf("Distributie: %s\n", distro_name(family));
    if (family == DISTRO_DEBIAN && !apt_install_dependencies()) {
        fprintf(stderr, "Dependencies niet geinstalleerd\n");
        return EXIT_FAILURE;
    }
        if (!extract_tarball(path, "work")) {
        fprintf(stderr, "Uitpakken van %s is mislukt\n", path);
        return EXIT_FAILURE;
    }

    printf("Uitgepakt in work/\n");
    const char *slash = strrchr(path, '/');
    const char *file_name = slash == NULL ? path : slash + 1;
    int name_length = (int)(strlen(file_name) - strlen(".tar.xz"));
    char source_dir[4096];
    int length = snprintf(source_dir, sizeof source_dir, "work/%.*s", name_length, file_name);

    if (length < 0 || (size_t)length >= sizeof source_dir) {
        fprintf(stderr, "Pad is te lang\n");
        return EXIT_FAILURE;
    }

    if (!configure_kernel(source_dir)) {
        fprintf(stderr, "Configureren van %s is mislukt\n", source_dir);
        return EXIT_FAILURE;
    }

    printf("Geconfigureerd: %s\n", source_dir);
    if (!build_kernel(source_dir, family)) {
        fprintf(stderr, "Compileren van %s is mislukt\n", source_dir);
        return EXIT_FAILURE;
    }

    printf("Klaar, de pakketten staan in work/\n");
    return EXIT_SUCCESS;
}

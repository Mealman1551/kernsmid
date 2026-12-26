#include "backend_rpm.h"
#include "process.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INPUT_PATH "build/rpm-backend-test-input.txt"

bool process_run(char *const arguments[])
{
    if (strcmp(arguments[0], "pkexec") != 0 ||
        strcmp(arguments[1], "dnf") != 0 ||
        strcmp(arguments[2], "install") != 0) {
        return false;
    }

    bool found_gcc = false;
    bool found_dwarves = false;
    bool found_rpm_build = false;

    for (size_t i = 3; arguments[i] != NULL; i++) {
        if (strcmp(arguments[i], "@development-tools") == 0) {
            return false;
        }
        found_gcc |= strcmp(arguments[i], "gcc") == 0;
        found_dwarves |= strcmp(arguments[i], "dwarves") == 0;
        found_rpm_build |= strcmp(arguments[i], "rpm-build") == 0;
    }

    return found_gcc && found_dwarves && found_rpm_build;
}

int main(void)
{
    FILE *input = fopen(INPUT_PATH, "w");

    if (input == NULL) {
        perror(INPUT_PATH);
        return EXIT_FAILURE;
    }

    fputs("y\n", input);
    fclose(input);

    if (freopen(INPUT_PATH, "r", stdin) == NULL) {
        perror(INPUT_PATH);
        remove(INPUT_PATH);
        return EXIT_FAILURE;
    }

    bool installed = rpm_install_dependencies();
    remove(INPUT_PATH);

    if (!installed) {
        fputs("RPM dependency list test failed\n", stderr);
        return EXIT_FAILURE;
    }

    puts("RPM dependency list test passed");
    return EXIT_SUCCESS;
}

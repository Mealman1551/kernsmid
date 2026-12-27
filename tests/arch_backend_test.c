#include "backend_arch.h"
#include "process.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INPUT_PATH "build/arch-backend-test-input.txt"

bool process_run(char *const arguments[])
{
    if (strcmp(arguments[0], "pkexec") != 0 ||
        strcmp(arguments[1], "/usr/bin/pacman") != 0 ||
        strcmp(arguments[2], "-S") != 0) {
        return false;
    }

    bool found_base_devel = false;

    for (size_t i = 3; arguments[i] != NULL; i++) {
        found_base_devel |= strcmp(arguments[i], "base-devel") == 0;
    }

    return found_base_devel;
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

    bool installed = arch_install_dependencies();
    remove(INPUT_PATH);

    if (!installed) {
        fputs("Arch dependency list test failed\n", stderr);
        return EXIT_FAILURE;
    }

    puts("Arch dependency list test passed");
    return EXIT_SUCCESS;
}

#include "backend_apt.h"
#include "process.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INPUT_PATH "build/apt-backend-test-input.txt"

bool process_run(char *const arguments[])
{
    if (strcmp(arguments[0], "pkexec") != 0 ||
        strcmp(arguments[1], "/usr/bin/apt-get") != 0 ||
        strcmp(arguments[2], "install") != 0 ||
        strcmp(arguments[3], "-y") != 0) {
        return false;
    }

    bool found_gawk = false;

    for (size_t i = 4; arguments[i] != NULL; i++) {
        found_gawk |= strcmp(arguments[i], "gawk") == 0;
    }

    return found_gawk;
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

    bool installed = apt_install_dependencies();
    remove(INPUT_PATH);

    if (!installed) {
        fputs("APT dependency list test failed\n", stderr);
        return EXIT_FAILURE;
    }

    puts("APT dependency list test passed");
    return EXIT_SUCCESS;
}

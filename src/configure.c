#include "configure.h"

#include <stdio.h>
#include <sys/utsname.h>

#include "process.h"

#define PATH_SIZE 4096

static bool join_path(char *result, size_t size, const char *left, const char *right)
{
    int length = snprintf(result, size, "%s%s", left, right);

    if (length < 0 || (size_t)length >= size) {
        fprintf(stderr, "Path is too long\n");
        return false;
    }

    return true;
}

bool configure_kernel(const char *source_dir)
{
    struct utsname system_info;

    if (uname(&system_info) != 0) {
        perror("uname");
        return false;
    }

    char current_config[PATH_SIZE];
    char new_config[PATH_SIZE];
    char config_tool[PATH_SIZE];

    if (!join_path(current_config, sizeof current_config, "/boot/config-", system_info.release) ||
        !join_path(new_config, sizeof new_config, source_dir, "/.config") ||
        !join_path(config_tool, sizeof config_tool, source_dir, "/scripts/config")) {
        return false;
    }

    char *const copy[] = { "cp", "--", current_config, new_config, NULL };
    
    char *const config_changes[] = {
        config_tool, "--file", new_config,
        "--set-str", "SYSTEM_TRUSTED_KEYS", "",
        "--set-str", "SYSTEM_REVOCATION_KEYS", "",
        "--set-str", "EFI_SBAT_FILE", "",
        "--disable", "DEBUG_INFO_DWARF_TOOLCHAIN_DEFAULT",
        "--disable", "DEBUG_INFO_DWARF4",
        "--disable", "DEBUG_INFO_DWARF5",
        "--enable", "DEBUG_INFO_NONE",
        NULL
    };

    char *const update[] = { "make", "olddefconfig", NULL };

    return process_run(copy) &&
           process_run(config_changes) &&
           process_run_in_directory(update, source_dir);
}
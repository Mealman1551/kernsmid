#include "configure.h"

#include <stdio.h>
#include <sys/stat.h>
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

static bool regular_file_exists(const char *path)
{
    struct stat info;
    return stat(path, &info) == 0 && S_ISREG(info.st_mode);
}

static bool find_current_config(char *result, size_t size, const char *release)
{
    char candidates[4][PATH_SIZE];

    snprintf(candidates[0], sizeof candidates[0], "/boot/config-%s", release);
    snprintf(candidates[1], sizeof candidates[1], "/boot/config");
    snprintf(candidates[2], sizeof candidates[2], "/usr/lib/modules/%s/build/.config", release);
    snprintf(candidates[3], sizeof candidates[3], "/lib/modules/%s/build/.config", release);
    for (size_t i = 0; i < 4; i++) {
        if (regular_file_exists(candidates[i])) {
            snprintf(result, size, "%s", candidates[i]);
            return true;
        }
    }

    return false;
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

    if (!join_path(new_config, sizeof new_config, source_dir, "/.config") ||
        !join_path(config_tool, sizeof config_tool, source_dir, "/scripts/config")) {
        return false;
    }
    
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

    bool configured = true;

    if (find_current_config(current_config, sizeof current_config, system_info.release)) {
        char *const copy[] = { "cp", "--", current_config, new_config, NULL };
        printf("Using existing kernel config: %s\n", current_config);
        configured = process_run(copy);
    } else {
        printf("No existing kernel config found; generating a default config\n");
        char *const default_config[] = { "make", "defconfig", NULL };
        configured = process_run_in_directory(default_config, source_dir);
    }

    return configured &&
           process_run(config_changes) &&
           process_run_in_directory(update, source_dir);
}

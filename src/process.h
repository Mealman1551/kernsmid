#ifndef KERNSMID_PROCESS_H
#define KERNSMID_PROCESS_H

#include <stdbool.h>

bool process_run(char *const arguments[]);
bool process_run_in_directory(char *const arguments[], const char *directory);

#endif

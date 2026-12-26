#ifndef KERNSMID_COLLECT_H
#define KERNSMID_COLLECT_H

#include <stdbool.h>

#include "distro.h"

bool collect_packages(const char *source_dir, enum distro_family family, const char *destination);

#endif
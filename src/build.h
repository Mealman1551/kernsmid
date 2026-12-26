#ifndef KERNSMID_BUILD_H
#define KERNSMID_BUILD_H

#include <stdbool.h>

#include "distro.h"

bool build_kernel(const char *source_dir, enum distro_family family);

#endif

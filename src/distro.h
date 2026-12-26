#ifndef KERNSMID_DISTRO_H
#define KERNSMID_DISTRO_H

enum distro_family {
    DISTRO_UNKNOWN,
    DISTRO_DEBIAN,
    DISTRO_FEDORA,
    DISTRO_ARCH
};

enum distro_family distro_detect(const char *os_release_path);
const char *distro_name(enum distro_family family);

#endif
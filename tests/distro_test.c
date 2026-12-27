#include "distro.h"

#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    const char *files[] = {
        "build/kernsmid-fedora-os-release",
        "build/kernsmid-rocky-os-release",
        "build/kernsmid-rhel-os-release",
        "build/kernsmid-debian-os-release",
        "build/kernsmid-ubuntu-os-release",
        "build/kernsmid-mint-os-release",
        "build/kernsmid-arch-os-release",
        "build/kernsmid-manjaro-os-release"
    };
    enum distro_family expected[] = {
        DISTRO_FEDORA,
        DISTRO_FEDORA,
        DISTRO_FEDORA,
        DISTRO_DEBIAN,
        DISTRO_DEBIAN,
        DISTRO_DEBIAN,
        DISTRO_ARCH,
        DISTRO_ARCH
    };

    for (size_t i = 0; i < 8; i++) {
        FILE *file = fopen(files[i], "w");

        if (file == NULL) {
            perror(files[i]);
            return EXIT_FAILURE;
        }

        switch (i) {
        case 0:
            fputs("NAME=\"Fedora Linux\"\nID=fedora\n", file);
            break;
        case 1:
            fputs("NAME=\"Rocky Linux\"\nID=\"rocky\"\nID_LIKE=\"rhel centos fedora\"\n", file);
            break;
        case 2:
            fputs("NAME=\"Red Hat Enterprise Linux\"\nID=\"rhel\"\nID_LIKE=\"fedora\"\n", file);
            break;
        case 3:
            fputs("NAME=\"Debian GNU/Linux\"\nID=debian\n", file);
            break;
        case 4:
            fputs("NAME=\"Ubuntu\"\nID=ubuntu\nID_LIKE=debian\n", file);
            break;
        case 6:
            fputs("NAME=\"Arch Linux\"\nID=arch\n", file);
            break;
        case 7:
            fputs("NAME=\"Manjaro Linux\"\nID=manjaro\nID_LIKE=arch\n", file);
            break;
        default:
            fputs("NAME=\"Linux Mint\"\nID=linuxmint\nID_LIKE=\"ubuntu debian\"\n", file);
            break;
        }

        fclose(file);

        enum distro_family actual = distro_detect(files[i]);

        if (actual != expected[i]) {
            fprintf(stderr, "%s: unexpected distribution family\n", files[i]);
            remove(files[i]);
            return EXIT_FAILURE;
        }

        remove(files[i]);
    }

    puts("Distribution detection tests passed");
    return EXIT_SUCCESS;
}

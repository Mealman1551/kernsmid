# Kernsmid

Compile and install Linux kernels from a source tarball.

Supported distributions: Debian, Ubuntu, Linux Mint, Arch Linux, Arch
derivatives, Fedora, RHEL, Rocky Linux, CentOS, and AlmaLinux. The program
builds DEB packages on Debian-, Ubuntu-, and Mint-based systems, RPM packages
on Fedora/RHEL-based systems, and Arch packages on Arch-based systems.

## Build

```sh
make
```

To remove the compiled program, extracted kernel sources, build artifacts, and
generated packages:

```sh
make clean
```

This removes `build/`, `work/`, and `build.log`. It does not delete the source
tarball passed to Kernsmid.

### Debian

Install the C compiler and build tools:

```sh
sudo apt update
sudo apt install build-essential gcc make
```

At runtime, Kernsmid installs the remaining required packages through
`pkexec` after you approve the request.

### Ubuntu

Install the C compiler and build tools:

```sh
sudo apt update
sudo apt install build-essential gcc make
```

Ubuntu is supported as a Debian-based distribution and produces DEB
packages.

### Linux Mint

Install the C compiler and build tools:

```sh
sudo apt update
sudo apt install build-essential gcc make
```

Linux Mint uses Ubuntu/Debian package management and is therefore treated
as a Debian-based distribution.

### Fedora / RHEL / Rocky Linux

Install the C compiler and tools required to build Kernsmid:

```sh
sudo dnf install gcc make
```

At runtime, Kernsmid asks for permission to install kernel build dependencies
as individual packages through `pkexec` or `sudo` and `dnf`. RHEL and Rocky
Linux may require additional repositories for some dependencies (for example,
CRB on RHEL/Rocky 9).

### Arch Linux

Install the C compiler and tools required to build Kernsmid:

```sh
sudo pacman -S --needed base-devel gcc make
```

Arch derivatives such as Manjaro, EndeavourOS, Artix, and CachyOS are
recognized through their Arch distribution identity or `ID_LIKE=arch`.

Before building, Kernsmid searches the running kernel's config in `/boot`,
`/lib/modules`, and `/usr/lib/modules`. If no existing config is available,
it generates a default kernel config with `make defconfig`.

## Run

```
./build/kernsmid {path to kernel tarball}
```

###### &copy; 2026 Nathan du Buy 

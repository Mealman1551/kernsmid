# Kernsmid

Compile and install Linux kernels from a source tarball.

Supported distributions: Debian, Ubuntu, Linux Mint, Fedora, RHEL,
Rocky Linux, CentOS, and AlmaLinux. The program builds DEB packages on
Debian-, Ubuntu-, and Mint-based systems, and RPM packages on
Fedora/RHEL-based systems.

## Build

```sh
make
```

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

At runtime, Kernsmid asks for permission to install missing kernel build
dependencies through `pkexec` or `sudo` and `dnf`. Rocky Linux and RHEL may
require repositories that provide development tools or kernel dependencies
to be enabled before installation succeeds (for example, CRB on RHEL/Rocky
9).

## Run

```
./build/kernsmid {path to kernel tarball}
```

###### &copy; 2026 Nathan du Buy 

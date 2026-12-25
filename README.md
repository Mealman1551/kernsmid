# Kernsmid

Compile and install Linux kernels from a source tarball.

## Build

```sh
mkdir -p build
gcc -std=c17 -D_POSIX_C_SOURCE=200809L -Wall -Wextra -Wpedantic -g src/main.c -o build/kernsmid
```
CC = gcc
CFLAGS = -std=c17 -D_POSIX_C_SOURCE=200809L -Isrc -Wall -Wextra -Wpedantic -g

TARGET = build/kernsmid
SOURCES = src/main.c src/extract.c src/distro.c src/process.c src/backend_apt.c \
          src/backend_rpm.c src/backend_arch.c src/configure.c src/build.c src/collect.c
HEADERS = src/extract.h src/distro.h src/process.h src/backend_apt.h \
          src/backend_rpm.h src/backend_arch.h src/configure.h src/build.h src/collect.h

.PHONY: all clean test

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	mkdir -p $(@D)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

test: build/distro_test build/apt_backend_test build/rpm_backend_test build/arch_backend_test
	build/distro_test
	build/apt_backend_test
	build/rpm_backend_test
	build/arch_backend_test

build/distro_test: tests/distro_test.c src/distro.c src/distro.h
	mkdir -p $(@D)
	$(CC) $(CFLAGS) tests/distro_test.c src/distro.c -o $@

build/apt_backend_test: tests/apt_backend_test.c src/backend_apt.c src/backend_apt.h src/process.h
	mkdir -p $(@D)
	$(CC) $(CFLAGS) tests/apt_backend_test.c src/backend_apt.c -o $@

build/rpm_backend_test: tests/rpm_backend_test.c src/backend_rpm.c src/backend_rpm.h src/process.h
	mkdir -p $(@D)
	$(CC) $(CFLAGS) tests/rpm_backend_test.c src/backend_rpm.c -o $@

build/arch_backend_test: tests/arch_backend_test.c src/backend_arch.c src/backend_arch.h src/process.h
	mkdir -p $(@D)
	$(CC) $(CFLAGS) tests/arch_backend_test.c src/backend_arch.c -o $@

clean:
	rm -rf build work build.log

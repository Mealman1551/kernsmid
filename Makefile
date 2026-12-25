CC = gcc
CFLAGS = -std=c17 -D_POSIX_C_SOURCE=200809L -Wall -Wextra -Wpedantic -g

TARGET = build/kernsmid
SOURCES = src/main.c src/extract.c src/distro.c src/process.c src/backend_apt.c \
          src/configure.c src/build.c
HEADERS = src/extract.h src/distro.h src/process.h src/backend_apt.h \
          src/configure.h src/build.h

$(TARGET): $(SOURCES) $(HEADERS)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	mkdir -p $(@D)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -rf build

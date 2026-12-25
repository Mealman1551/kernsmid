CC = gcc
CFLAGS = -std=c17 -D_POSIX_C_SOURCE=200809L -Wall -Wextra -Wpedantic -g

TARGET = build/kernsmid
SOURCES = src/main.c src/extract.c
HEADERS = src/extract.h

$(TARGET): $(SOURCES) $(HEADERS)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	mkdir -p $(@D)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -rf build
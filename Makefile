CC = cc
CFLAGS += -I./include -Wno-calloc-transposed-args
WARNINGS = -Wall -Wextra -pedantic

DEBUG = -O0 -g3 -fsanitize=address
RELEASE = -O3

SRC = $(wildcard src/*.c)

all: script

script:
	$(CC) $(WARNINGS) $(DEBUG) $(CFLAGS) $(SRC) -o script

clean:
	rm -rf script

release:
	$(CC) $(WARNINGS) $(RELEASE) $(CFLAGS) $(SRC) -o script

.PHONY: all script clean release

CC = clang

CFLAGS = -m64 -std=c11 -Wall -Wextra -pedantic -lm

DEBUG_FLAGS = -O0 -g
RELEASE_FLAGS = -O3

CONFIG ?= debug

FILES = $(shell find -name "*.c")

ifeq ($(CONFIG), debug)
	CFLAGS += $(DEBUG_FLAGS)
else
	CFLAGS += $(RELEASE_FLAGS)
endif

all: clean main

main:
	$(CC) $(FILES) $(CFLAGS) -o main

clean:
	-rm main

PHONY: all main clean

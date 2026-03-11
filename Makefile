
# Simple Makefile for 3x3 matrix project

# Toolchain (override via env or command line, e.g., `make CC=dcc`)
CC ?= gcc

# Common flags
CSTD_GCC = -std=c11
WARN_GCC = -Wall -Wextra -Wpedantic -Werror=implicit-function-declaration
OPTS_GCC = -O2

# Diab (dcc) rough equivalents (adjust per target/toolchain version)
# -Xc enforces ISO C compliance; -Xsize-opt prefers size; -XO opts level
CSTD_DCC = -Xc
WARN_DCC = -w # (Diab uses different warning switches; adjust as needed)
OPTS_DCC = -XO -Xsize-opt

ifeq ($(CC),dcc)
  CSTD = $(CSTD_DCC)
  WARN = $(WARN_DCC)
  OPTS = $(OPTS_DCC)
else
  CSTD = $(CSTD_GCC)
  WARN = $(WARN_GCC)
  OPTS = $(OPTS_GCC)
endif

CFLAGS ?= $(CSTD) $(OPTS) $(WARN)
INCLUDES = -Iinclude
LDFLAGS ?=

SRC = src/matrix3x3.c src/main.c
OBJ = $(SRC:.c=.o)

BIN_DIR = bin
TARGET = $(BIN_DIR)/matrix3x3

# Windows exe naming (naive check)
ifeq ($(OS),Windows_NT)
  TARGET := $(TARGET).exe
endif

.PHONY: all clean run

all: $(TARGET)

$(BIN_DIR):
	@mkdir -p $(BIN_DIR)

%.o: %.c include/matrix3x3.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(TARGET): $(BIN_DIR) $(OBJ)
	$(CC) $(OBJ) $(LDFLAGS) -o $(TARGET)

run: all
	$(TARGET)

clean:
	rm -f $(OBJ) $(TARGET)
	rmdir --ignore-fail-on-non-empty $(BIN_DIR) 2>/dev/null || true

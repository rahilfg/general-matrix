
# Makefile for extended NxN matrix project

CC   ?= gcc
CXX  ?= g++
BUILD ?= speed        # speed | size | debug
INLINE ?= off         # on | off (optional macro switch)

# Toolchain profiles
CSTD_GCC = -std=c11
WARN_GCC = -Wall -Wextra -Wpedantic -Werror=implicit-function-declaration
CSTD_DCC = -Xc
WARN_DCC = -w

ifeq ($(CC),dcc)
  CSTD = $(CSTD_DCC)
  WARN = $(WARN_DCC)
  # Diab opts: -XO (opt), -Xsize-opt (favor size)
  ifeq ($(BUILD),speed)
    OPTS = -XO
  else ifeq ($(BUILD),size)
    OPTS = -Xsize-opt
  else
    OPTS =
  endif
else
  CSTD = $(CSTD_GCC)
  WARN = $(WARN_GCC)
  ifeq ($(BUILD),speed)
    OPTS = -O2
  else ifeq ($(BUILD),size)
    OPTS = -Os
  else
    OPTS = -O0 -g
  endif
endif

# Inline toggle macro
ifeq ($(INLINE),on)
  INLINE_DEF = -DMAT_INLINE_ON
else
  INLINE_DEF =
endif

CFLAGS ?= $(CSTD) $(OPTS) $(WARN) $(INLINE_DEF)
CXXFLAGS ?= -std=c++17 $(OPTS) -Wall -Wextra
INCLUDES = -Iinclude
LDFLAGS ?= -lm

BIN_DIR = bin

# Sources
LIB_SRC = src/matrix.c src/matrix_io.c
MAIN_SRC = src/main.c
TEST_SRC = tests/test_main.c
BENCH_SRC = bench/bench.c
CPP_DEMO_SRC = examples/cpp_demo.cpp

LIB_OBJ = $(LIB_SRC:.c=.o)
MAIN_OBJ = $(MAIN_SRC:.c=.o)
TEST_OBJ = $(TEST_SRC:.c=.o)
BENCH_OBJ = $(BENCH_SRC:.c=.o)

# Targets
MAIN_TARGET = $(BIN_DIR)/matrixNxN
TEST_TARGET = $(BIN_DIR)/test_runner
BENCH_TARGET = $(BIN_DIR)/bench
CPP_DEMO_TARGET = $(BIN_DIR)/cpp_demo

ifeq ($(OS),Windows_NT)
  MAIN_TARGET := $(MAIN_TARGET).exe
  TEST_TARGET := $(TEST_TARGET).exe
  BENCH_TARGET := $(BENCH_TARGET).exe
  CPP_DEMO_TARGET := $(CPP_DEMO_TARGET).exe
endif

.PHONY: all clean run test bench cpp_demo

all: $(MAIN_TARGET)

$(BIN_DIR):
	@mkdir -p $(BIN_DIR)

# Pattern rules
%.o: %.c include/matrix.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Link
$(MAIN_TARGET): $(BIN_DIR) $(LIB_OBJ) $(MAIN_OBJ)
	$(CC) $(LIB_OBJ) $(MAIN_OBJ) $(LDFLAGS) -o $@

$(TEST_TARGET): $(BIN_DIR) $(LIB_OBJ) $(TEST_OBJ)
	$(CC) $(LIB_OBJ) $(TEST_OBJ) $(LDFLAGS) -o $@

$(BENCH_TARGET): $(BIN_DIR) $(LIB_OBJ) $(BENCH_OBJ)
	$(CC) $(LIB_OBJ) $(BENCH_OBJ) $(LDFLAGS) -o $@

$(CPP_DEMO_TARGET): $(BIN_DIR) $(LIB_OBJ) $(CPP_DEMO_SRC)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(LIB_OBJ) $(CPP_DEMO_SRC) -o $@

run: all
	$(MAIN_TARGET)

test: $(TEST_TARGET)
	$(TEST_TARGET)

# Bench variables
BENCH_N ?= 128
REPEAT ?= 4
bench: $(BENCH_TARGET)
	BENCH_N=$(BENCH_N) REPEAT=$(REPEAT) $(BENCH_TARGET)

clean:
	rm -f $(LIB_OBJ) $(MAIN_OBJ) $(TEST_OBJ) $(BENCH_OBJ) $(MAIN_TARGET) $(TEST_TARGET) $(BENCH_TARGET) $(CPP_DEMO_TARGET)
	rmdir --ignore-fail-on-non-empty $(BIN_DIR) 2>/dev/null || true

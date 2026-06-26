# Benchmark Makefile
# Build and run performance benchmarks for eink-gfx-lib

BENCHMARK_SRC = benchmark.c
BENCHMARK_EXE = benchmark

# Path to library
LIB_DIR = ../build
LIB_NAME = einkgfx

# Compiler settings
CC ?= gcc
CFLAGS ?= -O2 -Wall -Wextra
INCLUDES = -I../src
# Use static library for reliable linking
LDFLAGS = $(LIB_DIR)/lib$(LIB_NAME).a -lm

all: $(BENCHMARK_EXE)

$(BENCHMARK_EXE): $(BENCHMARK_SRC) $(LIB_DIR)/lib$(LIB_NAME).a
	$(CC) $(CFLAGS) $(INCLUDES) $< -o $@ $(LDFLAGS)

run: $(BENCHMARK_EXE)
	@echo "Running benchmarks..."
	LD_LIBRARY_PATH=$(LIB_DIR):$$LD_LIBRARY_PATH ./$(BENCHMARK_EXE)

clean:
	rm -f $(BENCHMARK_EXE)

.PHONY: all run clean

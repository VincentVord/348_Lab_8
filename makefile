# Makefile for task1 (combinations) and task2 (temperature converter)

# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c11

# Targets (executables)
TARGETS = task1 task2

# Default target
all: $(TARGETS)

# Compile task1
task1: task1.c
	$(CC) $(CFLAGS) -o task1 task1.c

# Compile task2
task2: task2.c
	$(CC) $(CFLAGS) -o task2 task2.c

# Clean up build files
clean:
	rm -f $(TARGETS)

# Run programs individually
run1: task1
	./task1

run2: task2
	./task2

# Makefile -- Personal Finance Tracker (fintrack)
#
# Targets:
#   make         Run clean, then compile, then build the distribution zip
#   make build   Compile all sources into the release/fintrack executable
#   make clean   Remove object files and the executable
#   make dist    Create dist/fintrack.zip for submission

CC      := gcc
CFLAGS  := -Wall -Wextra -std=c11 -Iinclude

SRC_DIR     := src
OBJ_DIR     := obj
RELEASE_DIR := release
DIST_DIR    := dist

TARGET  := $(RELEASE_DIR)/fintrack

# Every .c file in src/ compiles to a matching .o file in obj/.
SOURCES := $(wildcard $(SRC_DIR)/*.c)
OBJECTS := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SOURCES))

# Exactly what the assignment requires inside the submission archive.
DIST_CONTENTS := src include logs/transaction_log.txt report Makefile

.PHONY: all build clean dist

# Default target: bare `make` runs clean -> compile -> package, in that order.
# Each step is a separate sub-make so the ordering is guaranteed.
all:
	$(MAKE) clean
	$(MAKE) build
	$(MAKE) dist

# --- Compilation ---------------------------------------------------------

build: $(TARGET)

# Link all object files into the final executable.
$(TARGET): $(OBJECTS)
	@mkdir -p $(RELEASE_DIR)
	$(CC) $(CFLAGS) $(OBJECTS) -o $@
	@echo "Built $@"

# Compile one source file into an object file.
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# --- Distribution archive ------------------------------------------------

dist: build
	@mkdir -p $(DIST_DIR) report
	rm -f $(DIST_DIR)/fintrack.zip
	zip -r $(DIST_DIR)/fintrack.zip $(DIST_CONTENTS)
	@echo "Created $(DIST_DIR)/fintrack.zip"

# --- Cleanup -------------------------------------------------------------

clean:
	rm -rf $(OBJ_DIR)
	rm -f $(TARGET)
	@echo "Cleaned build artifacts"

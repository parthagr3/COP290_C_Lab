# Compiler and flags
CC=gcc
CFLAGS=-Wall -Wextra -O3 

# Source files
SRC=main.c globals.c grid.c formulas.c dependency.c parse.c queue.c bfs_and_toposort.c range.c set.c

# Target binary and directory
TARGET_DIR=target/release
TARGET=$(TARGET_DIR)/spreadsheet

# Default build rule
all: $(TARGET)

# Create target directory and compile
$(TARGET): $(SRC) | $(TARGET_DIR)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC) -lm

# Ensure the target directory exists
$(TARGET_DIR):
	mkdir -p $(TARGET_DIR)

# Clean rule to remove generated files
clean:
	rm -rf $(TARGET) $(TARGET_DIR)

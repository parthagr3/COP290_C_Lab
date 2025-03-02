# Compiler and flags
CC=gcc
CFLAGS= -O3 

# Source files (excluding test_cases.c for main build)
SRC_MAIN=main.c globals.c grid.c formulas.c dependency.c parse.c queue.c bfs_and_toposort.c range.c set.c
SRC_TEST=test_cases.c globals.c grid.c formulas.c dependency.c parse.c queue.c bfs_and_toposort.c range.c set.c

# Target binaries and directory
TARGET_DIR=target/release
TARGET_MAIN=$(TARGET_DIR)/spreadsheet
TARGET_TEST=$(TARGET_DIR)/test_program

TEX_MAIN=main.tex
PDF_REPORT=report.pdf


# Default build rule (builds spreadsheet only)
all: $(TARGET_MAIN)

# Build main program (ignores test_cases.c)
$(TARGET_MAIN): $(SRC_MAIN) | $(TARGET_DIR)
	$(CC) $(CFLAGS) -o $(TARGET_MAIN) $(SRC_MAIN) -lm

# Build test program (ignores main.c)
$(TARGET_TEST): $(SRC_TEST) | $(TARGET_DIR)
	$(CC) $(CFLAGS) -o $(TARGET_TEST) $(SRC_TEST) -lm

# Ensure the target directory exists
$(TARGET_DIR):
	mkdir -p $(TARGET_DIR)

# Run tests after compiling test_program
tests: $(TARGET_TEST)
	@echo "=== Running Tests ==="
	@$(TARGET_TEST)

report: $(TEX_MAIN)
	pdflatex -interaction=nonstopmode $(TEX_MAIN)
	pdflatex -interaction=nonstopmode $(TEX_MAIN)  # Run twice for references

# Clean rule to remove generated files
clean:
	rm -rf $(TARGET_MAIN) $(TARGET_TEST) $(TARGET_DIR)
	rm -f *.aux *.log *.out *.toc *.pdf *.bbl *.blg


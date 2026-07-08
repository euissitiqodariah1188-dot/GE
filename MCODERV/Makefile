# MCODERV AI - Makefile
# Pure C/C++ AI System - No External Libraries

CC = gcc
CXX = g++
CFLAGS = -Wall -Wextra -O2 -std=c11
CXXFLAGS = -Wall -Wextra -O2 -std=c++17
LDFLAGS = -lm

SRC_DIR = src
DATA_DIR = data
OUTPUT_DIR = output
CHATS_DIR = chats

# Source files
C_SOURCES = $(SRC_DIR)/mcoderv.c $(SRC_DIR)/main.c
HEADERS = $(SRC_DIR)/mcoderv.h

# Output binary
TARGET = mcoderv

# Default target
all: $(TARGET)

# Build the AI executable
$(TARGET): $(C_SOURCES) $(HEADERS)
	@echo "Building MCODERV AI System..."
	$(CC) $(CFLAGS) -I$(SRC_DIR) $(C_SOURCES) -o $(TARGET) $(LDFLAGS)
	@echo "Build complete: $(TARGET)"

# Debug build
debug: CFLAGS += -g -DDEBUG
debug: $(TARGET)

# Clean build artifacts
clean:
	rm -f $(TARGET)
	rm -f $(OUTPUT_DIR)/*.o
	rm -f *.zip
	rm -f *.tar.gz
	@echo "Clean complete."

# Create necessary directories
setup:
	mkdir -p $(DATA_DIR)
	mkdir -p $(OUTPUT_DIR)
	mkdir -p $(CHATS_DIR)
	@echo "Directories created."

# Run the AI
run: $(TARGET)
	./$(TARGET)

# Create sample data files if not exist
sample-data:
	@if [ ! -f $(DATA_DIR)/conversation_en.txt ]; then \
		echo "Creating sample English conversation data..."; \
		echo "Hello, how are you?\nI am fine, thank you!" > $(DATA_DIR)/conversation_en.txt; \
	fi
	@if [ ! -f $(DATA_DIR)/conversation_id.txt ]; then \
		echo "Creating sample Indonesian conversation data..."; \
		echo "Halo, apa kabar?\nSaya baik, terima kasih!" > $(DATA_DIR)/conversation_id.txt; \
	fi
	@if [ ! -f $(DATA_DIR)/c_keywords.txt ]; then \
		echo "Creating C keywords file..."; \
		echo "int char float double void" > $(DATA_DIR)/c_keywords.txt; \
	fi
	@if [ ! -f $(DATA_DIR)/cpp_keywords.txt ]; then \
		echo "Creating C++ keywords file..."; \
		echo "class struct namespace template" > $(DATA_DIR)/cpp_keywords.txt; \
	fi
	@if [ ! -f $(DATA_DIR)/c_libraries.txt ]; then \
		echo "Creating libraries file..."; \
		echo "stdio.h stdlib.h string.h iostream vector" > $(DATA_DIR)/c_libraries.txt; \
	fi
	@echo "Sample data files ready."

# Package as ZIP (requires zip command)
package: $(TARGET)
	@echo "Creating MCODERV.zip..."
	zip -r MCODERV.zip $(SRC_DIR) $(DATA_DIR) Makefile README.md 2>/dev/null || \
	tar -czf MCODERV.tar.gz $(SRC_DIR) $(DATA_DIR) Makefile README.md
	@echo "Package created."

# Show help
help:
	@echo "MCODERV AI System - Build Commands"
	@echo "===================================="
	@echo "make          - Build the AI system"
	@echo "make run      - Build and run"
	@echo "make debug    - Build with debug symbols"
	@echo "make clean    - Remove build artifacts"
	@echo "make setup    - Create directories"
	@echo "make sample-data - Create sample data files"
	@echo "make package  - Create ZIP/TAR archive"
	@echo "make help     - Show this help"

.PHONY: all clean run setup sample-data package help debug

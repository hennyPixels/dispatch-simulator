# Makefile for Fleet Telematics Dispatcher Console

CC = gcc
CFLAGS = -std=c2x -Wall -Wextra -O2 -D_GNU_SOURCE
LDFLAGS = -lm

# Source files
SOURCES = main.c telematics.c geography.c api_client.c fleet.c console.c
OBJECTS = $(SOURCES:.c=.o)
TARGET = dispatcher

# Default target
all: $(TARGET)

# Build the executable
$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) $(LDFLAGS) -o $(TARGET)
	@echo ""
	@echo "Build complete! Run with: ./$(TARGET)"
	@echo ""

# Compile object files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean build artifacts
clean:
	rm -f $(OBJECTS) $(TARGET)
	@echo "Clean complete."

# Run the program
run: $(TARGET)
	./$(TARGET)

# Show help
help:
	@echo "Fleet Telematics Dispatcher Console - Build System"
	@echo ""
	@echo "Targets:"
	@echo "  make          - Build the dispatcher console"
	@echo "  make clean    - Remove build artifacts"
	@echo "  make run      - Build and run the program"
	@echo "  make help     - Show this help message"
	@echo ""

.PHONY: all clean run help

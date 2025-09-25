# Compiler settings
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -g -Isrc -Iinclude

# Project name and files
TARGET = alu_calculator
SOURCES = src/main.cpp src/alu.cpp
HEADERS = include/alu.hpp
OBJECTS = $(SOURCES:.cpp=.o)

# Default target
all: $(TARGET)

# Build the main executable
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)

# Compile source files from src directory
src/%.o: src/%.cpp include/alu.hpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Run tests
test: $(TARGET)
	./$(TARGET) --test

# Run interactive mode
interactive: $(TARGET)
	./$(TARGET) --interactive

# Clean build files
clean:
	rm -f $(OBJECTS) $(TARGET)

# Install (optional - copies to /usr/local/bin)
install: $(TARGET)
	cp $(TARGET) /usr/local/bin/

# Help
help:
	@echo "Available targets:"
	@echo "  all         - Build the project (default)"
	@echo "  test        - Build and run tests"
	@echo "  interactive - Build and run in interactive mode"
	@echo "  clean       - Remove build files"
	@echo "  install     - Install to /usr/local/bin"
	@echo "  help        - Show this help"

# Declare phony targets
.PHONY: all test interactive clean install help
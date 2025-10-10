# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g

# Source files
SRCS = main.cpp

# Phony targets to force rebuild and avoid conflicts with files named 'all' or 'clean'
.PHONY: all clean main

# Default target
all: main

# Build main executable
main: $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o main

# Clean up previous executables
clean:
	rm -f main main.exe a.out a.exe

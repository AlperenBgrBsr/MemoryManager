# Compiler and Flags
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -g

# Target Executable
TARGET = memtest

# Source and Object Files
SRCS = main.cpp MemoryManager.cpp
OBJS = $(SRCS:.cpp=.o)

# Default Rule
all: $(TARGET)

# Link
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

# Compile
%.o: %.cpp MemoryManager.hpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean
clean:
	rm -f $(OBJS) $(TARGET)
	rm -rf *.dSYM

.PHONY: all clean

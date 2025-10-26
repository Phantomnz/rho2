# --- Compiler ---
CXX = g++

# --- Flags ---
# -I. tells the compiler to also look in this root folder (RHO2)
# -IC5cpp tells it to look in C5cpp
# -Ilogicgate tells it to look in logicgate
CXXFLAGS = -std=c++11 -Wall -g -I. -IC5cpp -Ilogicgate

# --- Target Executable ---
# We are building ONE new program called 'rhosim'
TARGET = rhosim

# --- Source Files ---
# These are all the .cpp files needed.
# Notice that main.cpp is here, but the old
# circuitsim.cpp, logicmain.cpp, and fouriersim.cpp are GONE.
SRCS = \
    C5cpp/matrix.cpp \
    C5cpp/vector.cpp \
    C5cpp/circuit.cpp \
    logicgate/loggatearraysim.cpp \
    main.cpp

# --- Object Files ---
# Automatic rule to turn all .cpp files into .o files
OBJS = $(SRCS:.cpp=.o)

# --- Rules ---

# Default rule: build the target
all: $(TARGET)

# Rule to link the final executable
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)
	@echo "--- Linking complete: $(TARGET) created. ---"

# Generic rule to compile a .cpp file into a .o file
# This handles our subdirectories automatically
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Rule to clean up generated files
clean:
	rm -f $(OBJS) $(TARGET) $(TARGET).exe
	@echo "--- Cleanup complete. ---"

# Phony targets are not files
.PHONY: all clean


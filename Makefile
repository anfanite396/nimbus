# Compiler and flags
CXX := g++
CXXFLAGS := -std=c++20 -Iinclude -Wall -Wextra -O2

# Output library
LIB := libnimbus.a

# Collect all .cpp files in src/ AND nimbus.cpp in root
SRC := $(shell find src -name '*.cpp') nimbus.cpp
OBJ := $(SRC:.cpp=.o)

# Demo file
DEMO := test_app
DEMO_SRC := test_app.cpp
DEMO_OBJ := $(DEMO_SRC:.cpp=.o)

all: $(LIB) $(DEMO)

# Build the static library
$(LIB): $(OBJ)
	@echo "Archiving $@"
	ar rcs $@ $(OBJ)

# Compile .cpp → .o
%.o: %.cpp
	@echo "Compiling $<"
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Link demo
$(DEMO): $(DEMO_OBJ) $(LIB)
	@echo "Linking $@"
	$(CXX) $(CXXFLAGS) $(DEMO_OBJ) -L. -lnimbus -o $(DEMO)

clean:
	rm -f $(OBJ) $(DEMO_OBJ) $(DEMO) $(LIB)

.PHONY: all clean

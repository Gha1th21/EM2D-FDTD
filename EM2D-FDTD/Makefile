CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2 -Iinclude

TARGET := em2d_fdtd

SRC := \
	src/main.cpp \
	src/core/Grid2D.cpp \
	src/core/Field2D.cpp \
	src/physics/Source.cpp \
	src/physics/MaxwellSolver.cpp \
	src/io/DataExporter.cpp

BUILD_DIR := build

OBJ := $(SRC:%.cpp=$(BUILD_DIR)/%.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: all
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

clear_output:
	rm -f output/fields/*.csv

.PHONY: all run clean clear_output

CXX = g++
CXXFLAGS = -O3 -Xpreprocessor -fopenmp -std=c++17 -Wall -Wextra -Iinclude -I/opt/homebrew/opt/libomp/include -arch arm64 -target arm64-apple-macos11
LDFLAGS = -L/opt/homebrew/opt/libomp/lib -lomp -arch arm64 -target arm64-apple-macos11

SRC_DIR = src
OBJ_DIR = obj
BIN_DIR = bin

SRCS = $(wildcard $(SRC_DIR)/*.cpp)
OBJS = $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SRCS))
TARGET = $(BIN_DIR)/text_analytics

.PHONY: all clean directories

all: directories $(TARGET)

directories:
	@mkdir -p $(OBJ_DIR) $(BIN_DIR)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $@ $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

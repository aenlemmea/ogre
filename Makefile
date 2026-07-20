CXX := g++

TARGET := ogre

SRC_DIR := source/
INC_DIR := source/include
BUILD_DIR := build/

SRCS := $(wildcard $(SRC_DIR)/*.cpp)
OBJS := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

HS_DIR := build/external/hyperscan-build/install

# Compiler flags
CXXFLAGS := -std=c++20 \
            -Wall \
            -Wextra \
            -Wpedantic \
            -g \
            -O0 \
            -I$(INC_DIR) \
			-I$(HS_DIR)/include \
            -MMD

LDFLAGS := -L$(HS_DIR)/lib -Wl,-rpath,$(HS_DIR)/lib
LDLIBS := -lhs -lcrypto

# Default target
all: $(TARGET)

# Link executable
$(TARGET): $(OBJS)
	$(CXX) $(OBJS) $(LDFLAGS) $(LDLIBS) -o $@

# Compile source files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Include dependency files
-include $(DEPS)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

run: $(TARGET)
	./$(TARGET)

rebuild: clean all

.PHONY: all clean run rebuild

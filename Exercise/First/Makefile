# Makefile til C++ projekt...
#
# Denne Makefile kompilerer hver src-fil til sin egen objektfil, samler algoritme-objekterne i et statisk bibliotek,
# linker app og tests med biblioteket, understøtter debug og release builds, genererer header-afhængigheder automatisk
# og indeholder hjælpe-targets til at køre app, teste og rydde op. Den genbygger kun det, der er ændret.

# Compiler og arkiveringsværktøj
CXX := g++
AR := ar

# Mapper
BUILD_DIR := build
SRC_DIR := src
INC_DIR := include
TEST_DIR := tests

# Output targets
TARGET := $(BUILD_DIR)/app
LIB := $(BUILD_DIR)/libclassics.a
TEST_BIN := $(BUILD_DIR)/tests

# Find alle source og test filer
SRCS := $(wildcard $(SRC_DIR)/*.cpp)
OBJS := $(SRCS:$(SRC_DIR)/%.cpp=$(BUILD_DIR)/%.o)
TEST_SRCS := $(wildcard $(TEST_DIR)/*.cpp)
TEST_OBJS := $(TEST_SRCS:$(TEST_DIR)/%.cpp=$(BUILD_DIR)/%.test.o)

# Build type: debug eller release
BUILD_TYPE ?= debug

ifeq ($(BUILD_TYPE),debug)
CXXFLAGS := -std=c++17 -Wall -Wextra -Og -g   # Debug: symbols + ingen optimering
else ifeq ($(BUILD_TYPE),release)
CXXFLAGS := -std=c++17 -Wall -Wextra -O2 -DNDEBUG  # Release: optimering og ingen debug-symboler
endif

# Inkluder include-mappen og aktiver automatisk header-afhængighed
CXXFLAGS += -I$(INC_DIR) -MMD -MP

# Marker hjælpe-targets som phony
.PHONY: all debug release clean run test

# Standard target: byg app og tests
all: $(TARGET) $(TEST_BIN)

# Specifik build-type targets
debug:
	$(MAKE) BUILD_TYPE=debug

release:
	$(MAKE) BUILD_TYPE=release

# Link app: main.o + bibliotek. Rækkefølgen er vigtig: main.o først, libclassics.a sidst
$(TARGET): $(BUILD_DIR)/main.o $(LIB)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Byg statisk bibliotek fra algoritme-objekter. Exkluder main.o
$(LIB): $(filter-out $(BUILD_DIR)/main.o,$(OBJS))
	$(AR) rcs $@ $^

# Byg test executable: test filer + statisk bibliotek
$(TEST_BIN): $(TEST_OBJS) $(LIB)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Pattern rules: kompiler .cpp til .o
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Pattern rule for test objektfiler
$(BUILD_DIR)/%.test.o: $(TEST_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Sørg for at build-mappen eksisterer
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Inkluder header afhængigheder automatisk
-include $(OBJS:.o=.d)
-include $(TEST_OBJS:.o=.d)

# --------------------------
# Hjælpe-targets
# --------------------------

run: $(TARGET)
	@echo "Running app with default args..."
	@$(TARGET) --hanoi 5

test: $(TEST_BIN)
	@echo "Running tests..."
	@./$(TEST_BIN)

clean:
	rm -rf $(BUILD_DIR)

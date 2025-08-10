# Compiler and flags
CXX = g++
CXXFLAGS = -g -Wall -Wextra -Wpedantic 

# Directories
SRC_DIR = src
INCLUDE_DIR = include
TEST_DIR = tests

# Files
SOURCES = $(SRC_DIR)/bike.cpp \
          $(SRC_DIR)/push_bike.cpp \
          $(SRC_DIR)/electric_bike.cpp \
          $(SRC_DIR)/rental_shop.cpp

HEADERS = $(INCLUDE_DIR)/bike.h \
          $(INCLUDE_DIR)/push_bike.h \
          $(INCLUDE_DIR)/electric_bike.h \
          $(INCLUDE_DIR)/rental_shop.h

MAIN = main.cpp

OBJECTS = $(SRC_DIR)/bike.o \
          $(SRC_DIR)/push_bike.o \
          $(SRC_DIR)/electric_bike.o \
          $(SRC_DIR)/rental_shop.o

EXECUTABLE = rental_shop

# Test executable
TEST_EXECUTABLE = test_runner

TEST_SOURCES = $(TEST_DIR)/bike_tests.cpp $(SRC_DIR)/bike.cpp \
               $(SRC_DIR)/push_bike.cpp $(SRC_DIR)/electric_bike.cpp \
               $(SRC_DIR)/rental_shop.cpp


# Rules
all: $(EXECUTABLE)

$(EXECUTABLE): $(OBJECTS) $(MAIN)
	$(CXX) $(CXXFLAGS) $(MAIN) $(OBJECTS) -o $(EXECUTABLE)

$(SRC_DIR)/%.o: $(SRC_DIR)/%.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

check: $(TEST_EXECUTABLE)
	@echo "Running tests..."
	./$(TEST_EXECUTABLE)

$(TEST_EXECUTABLE): $(TEST_SOURCES)
	$(CXX) $(CXXFLAGS) $(TEST_SOURCES) -o $(TEST_EXECUTABLE)

clean:
	rm -f $(OBJECTS) $(EXECUTABLE) $(TEST_EXECUTABLE)

CXX      = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra
SRC_DIR  = ./
SOURCES  = $(wildcard $(SRC_DIR)/*.cpp)
OBJECTS  = $(SOURCES:.cpp=.o)
TARGET   = project2

.PHONY: all clean run demo benchmark benchmark-quick

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(SRC_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

demo: $(TARGET)
	./$(TARGET) demo

benchmark: $(TARGET)
	./$(TARGET) benchmark

benchmark-quick: $(TARGET)
	./$(TARGET) benchmark quick

clean:
	rm -f $(SRC_DIR)/*.o $(TARGET)

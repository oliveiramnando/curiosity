CXX := clang++
CXXFLAGS := -std=c++20 -Wall -Wextra -Wconversion
CXXFLAGS += $(shell pkg-config --cflags raylib) -Iinclude
LDLIBS := $(shell pkg-config --libs raylib) 

TARGET := sand 
SRC := main.cpp button.cpp grid.cpp particle.cpp
HDRS := button.hpp grid.hpp particle.hpp

$(TARGET): $(SRC) $(HDRS) 
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET) $(LDLIBS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: run clean





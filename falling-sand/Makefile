CXX := clang++
CXXFLAGS := -std=c++20 -Wall -Wextra -Wconversion
CXXFLAGS += $(shell pkg-config --cflags raylib)
LDLIBS := $(shell pkg-config --libs raylib) 

TARGET := sand
SRC := main.cpp

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET) $(LDLIBS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: run clean





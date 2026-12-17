CXX := clang++ 
CXXFLAGS := -std=c++20 -Wall -Wextra -Wconversion
CXXFLAGS +=  -Iinclude

TARGET := order 
SRC := main.cpp 
# HDRS := 

$(TARGET): $(SRC) 
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: run clean





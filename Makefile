
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -I./src

SRC = $(wildcard src/*.cpp)
TARGET = stringproc

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean

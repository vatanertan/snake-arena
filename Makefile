CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -g
SRCS = $(wildcard src/*.cpp)
HDRS = $(wildcard src/*.h)

all: SnakeArena

SnakeArena: $(SRCS) $(HDRS)
	$(CXX) $(CXXFLAGS) -Isrc -o SnakeArena $(SRCS)

mem: all
	valgrind --leak-check=full --track-origins=yes ./SnakeArena $(INPUT)

clean:
	rm -f SnakeArena

.PHONY: all mem clean
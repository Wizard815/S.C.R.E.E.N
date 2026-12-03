# Host tests for the screen's core logic. Needs only g++.
CXXFLAGS = -std=c++17 -Wall -Wextra -Werror -O1 -g -fsanitize=address,undefined
SRC = lib/screen_core/src/ask.cpp lib/screen_core/src/json_mini.cpp lib/screen_core/src/tabs.cpp test/test_core.cpp

test: build/test_core
	./build/test_core

build/test_core: $(SRC) $(wildcard lib/screen_core/src/*.h)
	mkdir -p build
	$(CXX) $(CXXFLAGS) $(SRC) -o $@

clean:
	rm -rf build

.PHONY: test clean

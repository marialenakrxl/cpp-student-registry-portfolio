CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -Werror -O0 -g

CORE = Student.cpp Professor.cpp Lesson.cpp Foithtologio.cpp
UI = main.cpp NcursesUI.cpp
HEADERS = $(wildcard *.h)

.PHONY: all test clean

all: build/student-registry

build/student-registry: $(CORE) $(UI) $(HEADERS)
	mkdir -p build
	$(CXX) $(CXXFLAGS) $(CORE) $(UI) -lncursesw -o $@

build/registry-tests: tests/registry_tests.cpp $(CORE) $(HEADERS)
	mkdir -p build
	$(CXX) $(CXXFLAGS) -I. tests/registry_tests.cpp $(CORE) -o $@

test: build/registry-tests
	mkdir -p build/test-run
	cd build/test-run && ../registry-tests

clean:
	rm -rf build
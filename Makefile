CXX      ?= g++
CXXFLAGS ?= -std=c++20 -Wall -Wextra -Wpedantic -Wshadow -Wconversion -O2

all: carte_campus tests

carte_campus: main.cpp carte_campus.cpp carte_campus.hpp
	$(CXX) $(CXXFLAGS) main.cpp carte_campus.cpp -o $@

tests: tests.cpp carte_campus.cpp carte_campus.hpp
	$(CXX) $(CXXFLAGS) tests.cpp carte_campus.cpp -o $@

run: carte_campus
	./carte_campus

test: tests
	./tests

clean:
	rm -f carte_campus tests

.PHONY: all run test clean

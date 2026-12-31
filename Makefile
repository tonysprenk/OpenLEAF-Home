CXX ?= c++
CXXFLAGS ?= -O2
PYTHON ?= python3
FLAGS = $(CXXFLAGS) -std=c++17 -Wall -Wextra -pedantic
.PHONY: all demo test

all: test demo

build:
	mkdir -p $@

build/demo: home/demo.cpp home/home.cpp home/home.hpp | build
	$(CXX) $(FLAGS) home/demo.cpp home/home.cpp -o $@

build/test-home: home/test.cpp home/home.cpp home/home.hpp | build
	$(CXX) $(FLAGS) -UNDEBUG home/test.cpp home/home.cpp -o $@

build/test-restart: home/restart.cpp home/home.hpp | build
	$(CXX) $(FLAGS) home/restart.cpp -o $@

demo: build/demo
	cd build && ./demo

test: build/test-home build/test-restart demo
	./build/test-home
	./build/test-restart
	cmp build/home.svg docs/home.svg
	$(PYTHON) -B -m unittest discover -s tests -v
	$(PYTHON) -B -c "from xml.etree import ElementTree as E; assert all(E.parse('build/' + f + '.svg').getroot().get('viewBox') == '0 0 800 480' for f in ('home', 'energy', 'missing'))"

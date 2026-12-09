# FILE: Makefile
# DESC: Builds the HW-6 driver and unit tests.
#
#   make        build the driver (hw6) and the unit tests
#   make test   build and run the unit tests
#   make clean  remove built files

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g

all: hw6 run_tests

hw6: main.o adj_list.o hw6_algos.o
	$(CXX) $(CXXFLAGS) -o $@ $^

main.o: main.cpp hw6_algos.h adj_list.h
	$(CXX) $(CXXFLAGS) -c main.cpp

run_tests: test_main.o hw6_algos_test.o adj_list.o hw6_algos.o
	$(CXX) $(CXXFLAGS) -o $@ $^

# doctest's main function: compiled once and reused on later builds
test_main.o: test_main.cpp doctest.h
	$(CXX) $(CXXFLAGS) -c test_main.cpp

hw6_algos_test.o: hw6_algos_test.cpp hw6_algos.h adj_list.h doctest.h
	$(CXX) $(CXXFLAGS) -c hw6_algos_test.cpp

adj_list.o: adj_list.cpp adj_list.h
	$(CXX) $(CXXFLAGS) -c adj_list.cpp

hw6_algos.o: hw6_algos.cpp hw6_algos.h adj_list.h
	$(CXX) $(CXXFLAGS) -c hw6_algos.cpp

test: run_tests
	./run_tests

clean:
	rm -f hw6 run_tests *.o

.PHONY: all test clean

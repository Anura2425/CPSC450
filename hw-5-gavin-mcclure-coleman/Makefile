# FILE: Makefile
# DESC: Builds the HW-5 driver and unit tests.
#
#   make        build the driver (hw5) and the unit tests
#   make test   build and run the unit tests
#   make clean  remove built files

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g

all: hw5 run_tests

hw5: main.o adj_list.o dfs_algos.o graph_algos.o
	$(CXX) $(CXXFLAGS) -o $@ $^

main.o: main.cpp graph_algos.h dfs_algos.h adj_list.h
	$(CXX) $(CXXFLAGS) -c main.cpp

run_tests: test_main.o graph_algos_test.o adj_list.o dfs_algos.o graph_algos.o
	$(CXX) $(CXXFLAGS) -o $@ $^

# doctest's main function: compiled once and reused on later builds
test_main.o: test_main.cpp doctest.h
	$(CXX) $(CXXFLAGS) -c test_main.cpp

graph_algos_test.o: graph_algos_test.cpp graph_algos.h dfs_algos.h adj_list.h doctest.h
	$(CXX) $(CXXFLAGS) -c graph_algos_test.cpp

adj_list.o: adj_list.cpp adj_list.h
	$(CXX) $(CXXFLAGS) -c adj_list.cpp

dfs_algos.o: dfs_algos.cpp dfs_algos.h adj_list.h
	$(CXX) $(CXXFLAGS) -c dfs_algos.cpp

graph_algos.o: graph_algos.cpp graph_algos.h dfs_algos.h adj_list.h
	$(CXX) $(CXXFLAGS) -c graph_algos.cpp

test: run_tests
	./run_tests

clean:
	rm -f hw5 run_tests *.o

.PHONY: all test clean

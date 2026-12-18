
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

SRC = $(wildcard *.cpp)
OBJ = $(SRC:.cpp=.o)

library: $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJ)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f *.o library


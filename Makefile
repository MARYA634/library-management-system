CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Isrc
SRC = $(wildcard src/*.cpp)
OBJ = $(SRC:.cpp=.o)

library: $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJ)

src/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f src/*.o library

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

SRC = main.cpp src/game_io.cpp src/entities.cpp src/map.cpp
OBJS = $(SRC:.cpp=.o)
EXEC = main

$(EXEC): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(EXEC) $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(EXEC)
	./$(EXEC)

clean:
	rm -f $(OBJS) $(EXEC)
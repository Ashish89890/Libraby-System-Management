CXX = g++
CXXFLAGS = -std=c++17 -Iinclude

SRC = src/Book.cpp src/User.cpp src/Member.cpp src/Admin.cpp src/Library.cpp src/PersistenceManager.cpp src/UserFactory.cpp src/Observer.cpp
OBJ = $(SRC:.cpp=.o)

all: main

main: $(OBJ) main.o
	$(CXX) $(CXXFLAGS) -o main $(OBJ) main.o

main.o: main.cpp
	$(CXX) $(CXXFLAGS) -c main.cpp

clean:
	rm -f src/*.o main.o main

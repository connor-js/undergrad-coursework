CXX = g++
CXXFLAGS = -Wall -g
OBJECTS = Art.o Movie.o Painting.o
IODIR =../../proj4_IO

lab10: $(OBJECTS) lab10.cpp
	$(CXX) $(CXXFLAGS) $(OBJECTS) lab10.cpp -o lab10

Art.o: Art.h Art.cpp
	$(CXX) $(CXXFLAGS) -c Art.cpp

Movie.o: Movie.cpp Movie.h Art.o
	$(CXX) $(CXXFLAGS) -c Movie.cpp

Painting.o: Painting.cpp Painting.h Art.o
	$(CXX) $(CXXFLAGS) -c Painting.cpp

clean:
	rm *.o*
	rm *~ 

run:
	./lab10

val:
	valgrind ./proj4

debug:
	gdb gdbarg1 --args ./proj4

student:
	cp Bloon.h Basic.h Monkey.h Dart.h Boomerang.h Bomb.h Game.h proj4_sample1.txt proj4.cpp makefile ~/jdixon/pub/cs202/proj4

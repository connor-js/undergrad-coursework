CXX = g++
CXXFLAGS = -Wall

lab12: Pancakes.o lab12.cpp
	$(CXX) $(CXXFLAGS) Pancakes.o lab12.cpp -o lab12

Pancakes.o: Pancakes.h Pancakes.cpp
	$(CXX) $(CXXFLAGS) -c Pancakes.cpp

run:
	./lab12

clean:
	rm -f *~ *.o

val:
	valgrind ./lab12

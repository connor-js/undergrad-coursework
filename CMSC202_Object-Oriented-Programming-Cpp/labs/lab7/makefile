CXX = g++
CXXFLAGS = -Wall

lab7: lab7.cpp TaskManager.o
	$(CXX) $(CXXFLAGS) lab7.cpp TaskManager.o -o lab7

TaskManager.o: TaskManager.h TaskManager.cpp
	$(CXX) $(CXXFLAGS) -c TaskManager.cpp

run:
	./lab7

val:
	valgrind ./lab7

clean:
	rm *~ *.o

XX = g++
CXXFLAGS = -Wall -g

mytest: pqueue.o mytest.cpp
	$(CXX) $(CXXFLAGS) pqueue.o mytest.cpp -o mytest

pqueue.o: pqueue.o pqueue.cpp
	$(CXX) $(CXXFLAGS) -c pqueue.cpp


clean:
	rm *.o*
	rm *~ 

run:
	./mytest

val:
	valgrind --leak-check=full ./mytest




XX = g++
CXXFLAGS = -Wall -g

driver: pqueue.o driver.cpp
	$(CXX) $(CXXFLAGS) pqueue.o driver.cpp -o driver

pqueue.o: pqueue.o pqueue.cpp
	$(CXX) $(CXXFLAGS) -c pqueue.cpp


clean:
	rm *.o*
	rm *~ 

run:
	./driver

val:
	valgrind --leak-check=full ./driver




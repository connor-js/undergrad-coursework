XX = g++
CXXFLAGS = -Wall

mytest: satnet.o mytest.cpp
	$(CXX) $(CXXFLAGS) satnet.o mytest.cpp -o mytest

satnet.o: satnet.o satnet.cpp
	$(CXX) $(CXXFLAGS) -c satnet.cpp


clean:
	rm *.o*
	rm *~ 

run:
	./mytest

val:
	valgrind --leak-check=full ./mytest




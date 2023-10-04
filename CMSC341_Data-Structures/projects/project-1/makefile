XX = g++
CXXFLAGS = -Wall

mytest: csr.o mytest.cpp
	$(CXX) $(CXXFLAGS) csr.o mytest.cpp -o mytest

csr.o: csr.o csr.cpp
	$(CXX) $(CXXFLAGS) -c csr.cpp


clean:
	rm *.o*
	rm *~ 

run:
	./mytest

val:
	valgrind --leak-check=full ./mytest




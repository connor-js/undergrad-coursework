XX = g++
CXXFLAGS = -Wall -g

mytest: dealer.o mytest.cpp
	$(CXX) $(CXXFLAGS) dealer.o mytest.cpp -o mytest

dealer.o: dealer.cpp
	$(CXX) $(CXXFLAGS) -c dealer.cpp


clean:
	rm *.o*
	rm *~ 

run:
	./mytest

val:
	valgrind --leak-check=full ./driver




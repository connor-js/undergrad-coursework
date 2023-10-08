XX = g++
CXXFLAGS = -Wall

mytest: bingo.o mytest.cpp
	$(CXX) $(CXXFLAGS) bingo.o mytest.cpp -o mytest

bingo.o: bingo.o bingo.cpp
	$(CXX) $(CXXFLAGS) -c bingo.cpp


clean:
	rm *.o*
	rm *~ 

run:
	./mytest

val:
	valgrind --leak-check=full ./mytest




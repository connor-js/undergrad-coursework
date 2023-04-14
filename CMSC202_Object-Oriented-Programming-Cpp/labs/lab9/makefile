CXX = g++
CXXFLAGS = -Wall

lab9: NPC.o Patient.o Doctor.o lab9.cpp
	$(CXX) $(CXXFLAGS) NPC.o Patient.o Doctor.o lab9.cpp -o lab9

NPC.o: NPC.h NPC.cpp
	$(CXX) $(CXXFLAGS) -c NPC.cpp -o NPC.o

Doctor.o: Doctor.h Doctor.cpp NPC.o
	$(CXX) $(CXXFLAGS) -c Doctor.cpp -o Doctor.o

Patient.o: Patient.h Patient.cpp NPC.o
	$(CXX) $(CXXFLAGS) -c Patient.cpp -o Patient.o


run:
	./lab9

clean:
	rm *~

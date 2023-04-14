/*
* Doctor.h
* Based on this class declaration - you need to implement Doctor.cpp
*/

#ifndef DOCTOR_H
#define DOCTOR_H
#include "NPC.h"

class Doctor : public NPC {
public:
  //Default constructor
  Doctor();
  //Overloaded constructor
  Doctor(string, string, string, string, int); //name, description, dialogue, specialty, and years of experience
  //Outputs something like, "I suppose that would make me your superior! It's so nice to meet you!" or the inverse
  void IsSuperior(int); //Outputs whether the co-worker doctor is the player's superior based on their years of experience
  string GetSpeciality(); //Returns the name of the doctor's speciality
  int GetYears(); //Returns the number of years of experience
private:
  string m_specialty; //Name of the doctor's speciality
  double m_years; //Number of years of experience of the doctor
};
#endif

/*
* Patient
* Based on this class declaration, you need to implement the Patient.cpp file
*/
#ifndef PATIENT_H
#define PATIENT_H
#include "NPC.h"

class Patient : public NPC {
public:
  //Default constructor
  Patient(); //Default constructor
  //Overloaded constructor
  Patient(string, string, string, string, int, int); //Name, desc, dialogue, illness, pain, and health
  void Heal(int); //Increases patient's health based on doctor's power, determines if doctor successfully healed patient to full health (40-50 is healthy)
  string GetIllness(); //Returns the illness of the patient
  int GetPainLevel(); //Returns the pain level of the patient
  int GetHealth(); //Returns the health of the patient
private:
  string m_illness; //Name of the patient's illness
  int m_painLevel; //Patient's level of pain
  int m_health; //Patient's health
};

#endif

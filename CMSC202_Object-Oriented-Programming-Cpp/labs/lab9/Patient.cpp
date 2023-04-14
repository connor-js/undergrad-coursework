#include <iostream>
#include "Patient.h"
#include <string>
using namespace std;

//Default constructor
Patient() : m_name(name), m_desc("default"), m_dialogue("default"),
 m_illness("default"), m_pain("default"), m_health("default") {}

//Overloaded constructor
Patient(name, desc, dialogue, illness, pain, health) : m_name(name), m_desc(desc),
   m_dialogue(dialgoue), m_illness(illness), m_pain(pain), m_health(health) {} //Name, desc, dialogue, illness, pain, and health

void Heal(int); //Increases patient's health based on doctor's power, determines if doctor successfully healed patient to full health (40-50 is healthy)

string GetIllness(){
    return m_illness
} //Returns the illness of the patient

int GetPainLevel(){
    return m_pain
} //Returns the pain level of the patient

int GetHealth(){
    return m_health
} //Returns the health of the patient

}
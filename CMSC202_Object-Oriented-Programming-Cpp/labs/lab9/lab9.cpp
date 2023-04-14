/*
 * Lab9.cpp
 * Inheritance
 * This lab explores inheritance through the lens of NPC's (Non-Player Characters) in a text-based short story that takes place in a hospital. 
 */

#include <iostream>
#include <string>
#include <cstdlib>
#include <time.h>
#include "NPC.h"
#include "Doctor.h"
#include "Patient.h"

using namespace std;

// Requirement 1 - Populate these values (think of it like a mad libs!)
int m_age = 10;

const string HOSPITAL = "Mercy";

// STATISTICS (these can be whatever your creative mind desires)
//Basic NPC Stats
const string NPC_NAME = "Jerry"; //Random citizen
const string NPC_DESC = "A tall lad waits patiently at the crosswalk."; //Description of citizen
const string NPC_DIALOGUE = "Howdy sir! How you doin'? "; //Dialogue of citizen

//Co-worker Doctor Stats
const string D_NAME = "Dr. Jacob"; //Name of the Doctor
const string D_DESC = "A bold, charismatic man with a white coat and stethoscope sips on his morning cup of coffee."; //Desc of Doctor
const string D_DIALOGUE = "Top of the mornin\'!"; //Dialogue of Doctor
const string D_SPECIALITY = "neuroscience"; //Doctor's specialty
const int D_YEARS = 17; //Doctor's years of experience (5-20)

//Patient Stats
const string P_NAME = "Cynthia"; //Name of Patient
const string P_DESC = "A small, frail girl sits on the edge of the hospital bed."; //Desc of Patient
const string P_DIALOGUE = "I'm in pain!"; //Dialogue of Patient
const string P_ILLNESS = "pneumonia"; //Patient's illness type (flu, pneumonia, cold, fever, etc.)
const int P_PAIN = 6; //Patient's pain level (1-10)
const int P_HEALTH = 25; //Patient's health (1 - 49, 50 is considered "full health")

int main(){
  srand(time(NULL)); //Randomization for calculating user's years of experience
  NPC npc(NPC_NAME, NPC_DESC, NPC_DIALOGUE); //Create a new generic NPC
  Doctor doctor(D_NAME, D_DESC, D_DIALOGUE, D_SPECIALITY, D_YEARS); //Create a new doctor (co-worker)
  Patient patient(P_NAME, P_DESC, P_DIALOGUE, P_ILLNESS, P_PAIN, P_HEALTH); //Create a new patient

  int years = rand() % 16 + 5; //Give the user a random number of years of experience (5-20)
  string name;
  string greeting;
  int potency;

  //Request name from user
  cout << "Your Name: ";
  getline(cin, name, '\n');

  //Beginning of story
  cout << "Dr. " << name << ", Welcome to your First Day at Work!" << endl;
  cout << endl << "You are a doctor at " << HOSPITAL << " hospital." << endl;
  
  //Encounter a citizen (generic NPC)
  cout << "On your way to work, you come upon a local citizen." << endl;
  npc.Description();
  cout << endl;
  cout << "You approach them." << endl << endl;
  cout << npc.GetName() << " \"";
  npc.Talk();
  cout << "\"" << endl;
  cout << "Before you have the chance to reply, you realize you are late to work, so you scurry away." << endl << endl;
  
  //You meet a new NPC (doctor)
  cout << "You arrive to your workplace." << endl;
  cout << "You come upon another doctor, your co-worker." << endl;
  cout << "They seem very friendly." << endl;
  doctor.Description();
  cout << endl << "You decide to introduce yourself." << endl;
  cout << endl << "How would you like to greet them? ";
  getline(cin, greeting, '\n');
  cout << endl << "Dr. " << name << " \"" << greeting << "\"" << endl;
  cout << doctor.GetName() << ": \"";
  doctor.Talk();
  cout << "\"" << endl;
  cout << "You decide to inquire more about this enthusiastic doctor." << endl;
  cout << "Dr. " << name << ": \"Please, tell me more about yourself!\"" << endl;
  cout << doctor.GetName() << ": \"I specialize in " << doctor.GetSpeciality() << ", and I have " << doctor.GetYears() << " years of experience.";
  cout << "\"" << endl;
  cout << name << ": \"I'm the new doctor here. I have been in the field for " << years << " years.\"" << endl;
  doctor.IsSuperior(years);
  cout << "Before you could respond, you realize you already have a patient waiting, so you scurry away." << endl << endl;

  //You meet a new NPC (patient)
  cout << "You enter room 218." << endl;
  patient.Description();
  cout << endl << endl;
  cout << patient.GetName() << ": \"";
  patient.Talk();
  cout << "\"" << endl;
  cout << "You decide to ask them what brings them in today." << endl;
  cout << patient.GetName() << ": \"I am experiencing symptoms of " << patient.GetIllness() << ".\"" << endl;
  cout << "Dr. " << name << ": \"On a scale of 1-10, what is your pain level?\"" << endl;
  cout << "\"I am experiencing a pain level of " << patient.GetPainLevel() << ".\"" << endl;
  cout << endl << "Dr. " << name << ", what is the potency level of the medicine you are going to administer to the patient? (1-50): ";
  cin >> potency;
  cout << endl;
  patient.Heal(potency);

  return 0;
}

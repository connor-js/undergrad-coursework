#include <iostream>
#include "NPC.h"
#include <string>
using namespace std;

  Doctor() : m_name("default"), m_desc("default"),
   m_dialogue("default"), m_specialty("default"), m_years(1) {}
  
  Doctor(name, desc, dialgoue, speciality, years) : m_name(name), m_desc(desc),
   m_dialogue(dialgoue), m_specialty(speciality), m_years(years) {}

  void IsSuperior(doct_age){
    if (m_age < doct_age){
        cout << "I suppose that would make me your superior! It's so nice to meet you!" <<
    }
  }
 
  string GetSpeciality(){
    return m_specialty;
  } 
  
  int GetYears(){
    return m_years;

  }
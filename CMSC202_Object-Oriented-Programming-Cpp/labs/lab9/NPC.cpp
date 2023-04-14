#include <iostream>
#include "NPC.h"
#include "lab9.cpp"
#include <string>
using namespace std;

NPC() : m_name("default"), m_desc("default"), m_dialogue("default") {}

NPC(name, desc, dialogue) : m_name(name), m_desc(desc), m_dialogue(dialogue) {}

void Talk(){
  cout << m_dialogue << endl;
}

void Description(){
  cout << m_desc << endl;
}

string GetName(){
  return m_name;
}

string GetDesc(){
  return m_desc;
}

string GetDialogue(){
  return m_dialogue;

}
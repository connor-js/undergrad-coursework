/*
File: Pancakes.cpp
*/

#include "Pancakes.h"

//Default constructor
Pancakes::Pancakes(){
  m_size = 0;
}

//Implement Copy Constructor here
Pancakes::Pancakes(const Pancakes &source) {
  /**************************
  *    Student code here    *
  *    Iterate through source *
  **************************/
  m_size = source.m_size;
  cout << m_size << endl;

  for (int i=0; i < m_size; i++){
    m_pancakes.push_back(new string(*source.m_pancakes.at(i)));
  }
  cout << "END TEST" << endl;
}

//Implement Overloaded Assignment Operator here
Pancakes &Pancakes::operator=(const Pancakes &source) {
  /**************************
  *    Student code here    *
  *    Deallocate destination then repopulate from source  *
  **************************/
  for(int i = 0; i < m_pancakes.size(); i++){
    delete m_pancakes.at(i); //Deletes the data in the vector
    m_pancakes.at(i) = nullptr; //Sets the pointer to NULL
    }

  m_size = source.m_size;
  cout << m_size << endl;

  for (int i=0; i < m_size; i++){
    m_pancakes.push_back(new string(*source.m_pancakes.at(i)));
  }
}

//Implement Destructor here
Pancakes::~Pancakes() {
  /**************************
  *    Student code here    *
  *    Deallocate each      *
  **************************/
  for(int i = 0; i < m_size; i++){
    delete m_pancakes.at(i); //Deletes the data in the vector
    m_pancakes.at(i) = nullptr; //Sets the pointer to NULL
    }
}

int Pancakes::GetSize() {
  return m_size;
}

void Pancakes::Insert(const string &cake) {
  // This insert will put the pancake at the beginning of the vector 
  vector<string*>::iterator it = m_pancakes.begin();
  string *temp = new string(cake);
  m_pancakes.insert(it, temp);
  m_size++;
}

void Pancakes::DeleteFirst() {
  if (m_size == 0) {
    cout << "All the pancakes have been eaten!" << endl;
  } else {
    // This will delete the pancake at the beginning of the vector
    vector<string*>::iterator it = m_pancakes.begin();
    delete m_pancakes.at(0);
    m_pancakes.erase(it);
    m_size--;
  }
}

ostream &operator<<(ostream &os, const Pancakes &source) {
  os << "Pancake Stack Order: (SIZE : " << source.m_size << ")" << endl;
  for (int i = 0; i < source.m_size; i++) {
    os << i + 1 << ". " << *source.m_pancakes[i] << endl;
  }
  return os;
}

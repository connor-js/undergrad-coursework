/*
File: Pancakes.h
Header file for the Pancakes class
*/
#ifndef PANCAKES_H
#define PANCAKES_H

#include <iostream>
#include <string>
#include <vector> 
using namespace std;

class Pancakes {
public:
  //Default Constructor
  Pancakes();
  
  //Copy Constructor
  Pancakes(const Pancakes &source);
  
  //Overloaded Assignment Operator
  Pancakes &operator=(const Pancakes &source);

  //Destructor
  ~Pancakes();
  
  //Getter for the size of the pancake stack
  int GetSize();

  //Inserts a pancake onto the pancake stack
  void Insert(const string &cake);

  //Removes the top pancake on the stack
  void DeleteFirst();

  //Friend Function, overloaded << operator
  friend ostream &operator<<(ostream &os, const Pancakes &source);

private:
  int m_size;                        //Number of Pancakes in the stack
  vector<string*> m_pancakes;        //Vector of pancakes
};

#endif

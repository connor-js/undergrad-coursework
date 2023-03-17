//Name: Clothes.h
//Desc: Header for lab 6
//Date: 3/9/2023

#ifndef CLOTHES_H
#define CLOTHES_H

#include <iostream>
#include <string>
using namespace std;

class Clothes{
public:
  Clothes(); //default constructor

  Clothes(int size, int type); //overloaded constructor

  //GetSize() returns the size of the clothing item
  int GetSize();

  //GetType() returns the type of the clothing item
  int GetType();

  //SetSize() sets m_size to size
  void SetSize(int size);

  //SetType() sets m_type to type
  void SetType(int type);
  
private:
  int m_size; //Size of piece of clothing
  int m_type; //Type of clothing
  
};

#endif

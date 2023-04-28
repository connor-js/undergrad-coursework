/***************************************************************************** 
 ** File: lab11a.cpp                                                      
 ** Lab: CMSC 202 Lab 11a - Templates
 ** Author:  CMSC 202            
 **
*****************************************************************************/
#include <iostream>
#include <string>
using namespace std;

/*
Implement the functions setToLowest and displayAll so they are templated for 
any three variables of the same type. 

setToLowest will find the variable of the three that is lowest and set all 
three variables to the one determined as lowest. Note that for strings, 
comparison operators will still use the ASCII table. 

displayAll will take the three variables and display them as 
"Input1: [variable data] 
 Input2: [variable data] 
 Input3: [variable data]"
 */
//******Declare setToLowest here
template <class T>
void setToLowest(T&, T&, T&);


//displayAll provided for you
template <class T>
void displayAll(T&, T&, T&);

int main () {
  //string case
  string console1 = "Xbox";
  string console2 = "PlayStation";
  string console3 = "Switch";
  cout << "Set all three strings to lowest of " << console2 << ", " << console1 << ", and " << console3 << endl;
  cout << "Before:" << endl;
  displayAll(console2, console1, console3);
  setToLowest(console2, console3, console1);
  cout << "After:" << endl;
  displayAll(console2, console3, console1);
  cout << endl;
  
  //integer case
  int num1 = 202;
  int num2 = 341;
  int num3 = 421;
  cout << "Set all three ints to lowest of " << num1 << ", " << num2 << ", and " << num3 << endl;
  cout << "Before:" << endl;
  displayAll(num1, num2, num3);
  setToLowest(num1, num2, num3);
  cout << "After:" << endl;
  displayAll(num1, num2, num3);
  cout << endl;
  
  //float case
  float float1 = 3.5;
  float float2 = 2.7;
  float float3 = 0.8;
  cout << "Set all three floats to lowest of " << float1 << ", " << float2 << ", and " << float3 << endl;
  cout << "Before:" << endl;
  displayAll(float1, float2, float3);
  setToLowest(float1, float2, float3);
  cout << "After:" << endl;
  displayAll(float1, float2, float3);
  cout << endl;

  return 0;
}


//*****Implement setToLowest here*****
//Set all three arguments equal to the lowest
//of the three.
template <class T>
void setToLowest(T& inputOne, T& inputTwo, T& inputThree){
  if (inputOne > inputTwo and inputOne > inputThree){
    inputTwo = inputOne;
    inputThree = inputOne;
  }

  if (inputTwo > inputOne and inputTwo > inputThree){
    inputOne = inputTwo;
    inputThree = inputTwo;
  }

  if (inputThree > inputTwo and inputThree > inputOne){
    inputTwo = inputThree;
    inputOne = inputThree;
  }
}



//Display all three arguments formatted as directed

template <class T>
void displayAll(T& input1, T& input2, T& input3) {
  cout << "\tInput1: " << input1 << endl;
  cout << "\tInput2: " << input2 << endl;
  cout << "\tInput3: " << input3 << endl;
}

/*****************************************
 ** File:    lab3.cpp
 ** Project: CMSC 202 Lab 3, Spring 2023
 **
 ** Lab 3 involves using arrays. In this file you need to
 ** implement the makePalindrome() function as well as populate the c-string
 ** (array of characters)
 ***********************************************/
#include <iostream>
using namespace std;

//Implement global constant MAX_SIZE HERE********
int MAX_SIZE = 100;

// Function Prototype for makePalindrome Provided********
void makePalindrome(char array[]); //Provided

//Implement main HERE*********
int main() {
  // Declare your necessary variable(s)
  char str[MAX_SIZE];
  char palendrome;

  
  // Populate your array.
  cout << "Enter a string: " << endl;
  cin >> str;


  
  // Display the original c-string (array)
  cout << "Your original string is " << str << endl;

  
  //Call makePalindrome()
  makePalindrome(str);


  //Display Palindrome: then the modified c-string

}

// Implement makePalindrome() here
void makePalindrome(char array[]) {
  //Declare variable(s)
  int arrayLength;
  int count = 0;

  //Calculate the size of the meaningful c-string (hint: use \0)
  while(array[count] != '\0'){
    count += 1;
  }

  arrayLength = count;



  

  //Loop the c-string and add the characters to the end
  for (int i = 0; i < arrayLength + 1; i++){
    array[i + count] = array[count - i];
  } 

  for (int i = 0; i < arrayLength * 2 + 1; i++){
    cout << array[i];
  }
}

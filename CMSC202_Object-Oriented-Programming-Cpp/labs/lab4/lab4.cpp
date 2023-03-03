/*****************************************
 ** File:    lab4.cpp
 ** Project: CMSC 202 Lab 4, Spring 2023
 **
 ** Lab 4 involves passing data to void functions by reference and by using pointers.
 **
 ***********************************************/
#include<iostream>
using namespace std;

//Constants (including the number of feet in a mile and meters in a kilometer)
const int feetInMile = 5280;
const int metersInKilometer = 100;





//Function Prototypes for two functions described
void toMeters(double &distance);
void toFeet(double *distance);


int main(){
  double distance = 0.0; //Input for converting
  int choice = 0; //Menu choice

  double *ptrDistance = &distance;

  cout<<"Welcome to Distance Conversion tool " <<endl << endl;
 
  do {
    cout << "Please select below: " << endl;
    cout << "1. Convert from feet to meters" << endl;
    cout << "2. Convert from meters to feet" << endl;
    cout << "3. Exit"<< endl;
    cin >> choice; 
    
    //check for validation
    if (choice < 1 || choice > 3) {
      while (choice < 1 || choice > 3) {
	cout << "\nInvalid selection. Please re-enter: " << endl;
	cin >> choice;
      }
    }
    if (choice == 1){
      cout<<"\nDistance in feet: " ;
      cin >> distance;
      toMeters(distance);
      cout << "Distance in meters: " << distance << endl;
    }
    
    if (choice == 2){
      cout<<"\nDistance in meters: " ;
      cin >> distance;
      toFeet(ptrDistance);
      cout << "Distance in feet: " << distance << endl;
    }
    
    cout << endl;
    
  }while(choice != 3);
  
  cout << "Have a good one!" << endl;
  
  return 0;
}

//Write function toMeters here
//Convert from feet to meters using pass by reference
void toMeters(double &distance){
  distance = distance * 3.281;
  if (distance > metersInKilometer){
    cout << "larger than a kilometer" << endl;
  }
}





//Write function toFeet here
//Convert from meters to feet using pointers
void toFeet(double *distance){
  *distance = *distance * 0.305;

  if (*distance > feetInMile){
    cout << "larger than a mile" << endl;
  }
}

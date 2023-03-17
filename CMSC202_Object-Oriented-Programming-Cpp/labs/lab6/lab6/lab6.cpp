//Name: Lab 6
//Description: Practicing vectors and enums
//Date: 3/9/2023

#include "Clothes.h"
#include <iostream>
#include <vector>
using namespace std;

//Enum to store the size of the clothing
enum clothingSize{                                                                                                                                         
  SMALL = 1,
  MEDIUM = 2,
  LARGE = 3,                                                                                                                             
};

//Enum to store the type of clothing
enum clothingType{                                                                                                                                         
  SHIRT = 1,
  PANT = 2,                                                                                                                                               
};  

//REQUIRED FUNCTION TO COMPLETE
void addToCloset(vector<Clothes> &Closet){
  //Ask the user how many items they want to put in their closet
  //For each item of clothing, ask what type (int between 1 - 2) and size (int between 1 - 3) of clothing they want it to be.
  //Push the new clothing object to the passed closet (vector)


  //Ask how the user how many items to put in the closet




  

  //For each item to be put in the closet
  //Ask the user what type of clothing it is
  //Ask the user what size the clothing is




  


  
  //creating our clothing object and pushing it to vector
  
  
}

//FUNCTION TO COMPLETE
void DisplayWithoutIterator(vector<Clothes> &Closet){
  //Let's output how many items there are in our vector/closet
  //Then list each item by outputting its color, type, and size
  //Utilize the enums at the top of this cpp file when outputting the size
  //Outputting the clothing type has already been done for you to help you output the size
 
  cout << "We have " << Closet.size() << " pieces of clothing in our closet: " << endl;

  //Provided as example
  for(unsigned int i = 0; i < Closet.size(); i++){
    switch(Closet.at(i).GetType()) {
      case SHIRT:
	cout << "A shirt that is";
	break;
	
      case PANT:
	cout << "A pair of pants that is";
	break;
      default:
	cout << " error" << endl;
	break;
      }

    //Use a switch statement to output the size and end with a period.
  
  }
}

//If everything else is done, complete this function using iterators
void DisplayWithIterator(vector<Clothes> &Closet){
  //This function is almost exactly like DisplayWithoutIterator(). The difference is
  //we must use an iterator.

}


//Provided
//Creates a new vector of laundry named closet
//Calls add to closet
//Display closet without using an iterator (DisplayWithoutIterator)
//Optional: Practicing with iterator
int main(){
  vector<Clothes> Closet;
  addToCloset(Closet);
  cout << "Displaying closet without iterator" << endl;
  DisplayWithoutIterator(Closet);
  cout << endl;
  cout << "Displaying closet using iterator" << endl;
  DisplayWithIterator(Closet);
  cout << "Goodbye!" << endl;
  return 0;
}

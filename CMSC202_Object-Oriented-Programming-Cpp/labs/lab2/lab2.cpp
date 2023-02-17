/*
Title: lab2
Author: Connor Silbiger
Date: 2/16/23
Description: Game were user inputs a dogs name and age
then selects activites to do with said dog three times.
*/

// Namespace is defined and iostream is imported.
#include <iostream>
using namespace std;

// Function prototype is declared.
double productOfInts();
void lessThanThirty(int number);
double totaledNumber;

int main () {
  // Function is called.
  totaledNumber = productOfInts();
  lessThanThirty(totaledNumber);

  // Main is ended.
  return 0;
}

double productOfInts(){
  // Needed variable are defined.
  int numOfTimes;
  double numberToMultiply;
  double total;

  // Total is defined so code works.
  total = 1;

  // Number of times to multiply is gathered.
  cout << "How many integers would you like to multiply?" << endl;
  cin >> numOfTimes;

  // For loop runs multiplying to get total.
  for (int i = 0; i < numOfTimes; i++){
    cout << "Enter Number to multiply" << endl;
    cin >> numberToMultiply;

    // Total is calculated.
    total = total * numberToMultiply;
  }

  // Final total is output.
  cout << "You Multipled " << numOfTimes << " times giving a total of " << total << endl;

  return total;

}

void lessThanThirty(int number){
  if (number < 30){
    cout << "Your multiple is less than 30" << endl;
  }

  else
    cout << "Your number is greater than 30" << endl;

}
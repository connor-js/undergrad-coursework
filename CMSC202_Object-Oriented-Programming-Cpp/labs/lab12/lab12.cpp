/*
File: lab12.cpp
*/

#include "Pancakes.h"

int main() {
    //Default Constructor Called
    Pancakes order1;

    order1.Insert("Buttermilk Pancake");        //Adds Buttermilk Pancake to order1
    order1.Insert("Chocolate Chip Pancake");    //Adds Chocolate Chip Pancake to order1
    order1.Insert("Blueberry Pancake");         //Adds Blueberry Pancake to order1
    order1.Insert("Banana Pancake");            //Adds Banana Pancake to order1
    order1.Insert("Pumpkin Pancake");           //Adds Pumpkin Pancake to order1
  

    cout << "\nPancake Order 1:\n" << order1 << endl;

    cout << "Pancake Order 1 COPY (copy constructor) with 2 items deleted\n" << endl;
    Pancakes order1Copy(order1); //Calls the Pancakes copy constructor
    order1Copy.DeleteFirst(); //Deletes item
    order1Copy.DeleteFirst(); //Deletes item
    cout << order1Copy; //Calls overloaded << operator, outputs the m_pancakes list

    //Test 1. order1 and order1Copy must have different memory addresses
    //        AND  # of items in m_pancakes(Deep Copy)
    if ((&order1 != &order1Copy) && order1.GetSize() != order1Copy.GetSize()) {
      cout << "Copy constructor test PASSED" << endl;
    }else {
      cout << "Copy constructor test FAILED" << endl;
    }

    Pancakes order2; //Creates new order

    order2.Insert("Blueberry Pancake");            //Adds Blueberry Pancake to order2
    order2.Insert("Banana Pancake");               //Adds Banana Pancake to order2
    order2.Insert("Buttermilk Pancake");           //Adds Buttermilk Pancake to order2

    cout << "\nPancake Order 2:\n" << order2 << endl;

    cout << "Pancake Order 2 COPY (overloaded assignment operator) with 3 items inserted\n" << endl;

    Pancakes order2Copy;
    order2Copy = order2; //Calls the overloaded assignment operator on order2Copy, setting it to order2
    order2Copy.Insert("Cinnamon Pancake");
    order2Copy.Insert("Blueberry Pancake");
    order2Copy.Insert("Pumpkin Pancake");
    cout << order2Copy << endl;

    //Test 2. order2 and order2Copy must have different memory addresses and # of items (Deep Copy)
    if ((&order2 != &order2Copy) && order2.GetSize() != order2Copy.GetSize()) {
      cout << "Overloaded Assignment Operator test PASSED" << endl; 
    }else{
      cout << "Overloaded Assignment Operator test FAILED" << endl;
    }

    cout << "Do not forget to run this in Valgrind!" << endl;
}

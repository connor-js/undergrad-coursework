#include "dealer.h"
#include <math.h>
#include <algorithm>
#include <random>
#include <vector>

// Initiallises hash function
unsigned int hashCode(const string str);


class Tester {
public:
    // Function: insert 
    // Case: Inserts non colliding points into hash
    // Expected result: Cars are in correct buckets
    bool testInsertNoCollision(){
        // Creates Table
        CarDB carCollection = CarDB(101, hashCode, DOUBLEHASH);

        // Inserts the cars
        carCollection.insert(Car("car1", 1, 1000, true));
        carCollection.insert(Car("car2", 1, 1100, true));
        carCollection.insert(Car("car3", 1, 1200, true));
        carCollection.insert(Car("car4", 1, 1300, true));
        carCollection.insert(Car("car5", 1, 1400, true));

        // Checks if cars are in the spots they should calced to be in
        // and that size has been correctly updated, if
        // so returns true
        if (carCollection.m_currentTable[99].getModel() == "car1" and
            carCollection.m_currentTable[100].getModel() == "car2" and
            carCollection.m_currentTable[0].getModel() == "car3" and
            carCollection.m_currentTable[1].getModel() == "car4" and
            carCollection.m_currentTable[2].getModel() == "car5" and
            carCollection.m_currentSize == 5
        ){return true;}

        // Otherwise false as cars insert into the wrong buckets
        else{return false;}
    }

    // Function: getCar (error case)
    // Case: Tries to find car in table that doesen't exist
    // Expected result: Returns an empty car
    bool testFindErrorCase(){
        // Creates Table
        CarDB carCollection = CarDB(101, hashCode, DOUBLEHASH);

        // Inserts the cars
        carCollection.insert(Car("car1", 1, 1000, true));
        carCollection.insert(Car("car2", 1, 1100, true));
        carCollection.insert(Car("car3", 1, 1200, true));
        carCollection.insert(Car("car4", 1, 1300, true));
        carCollection.insert(Car("car5", 1, 1400, true));

        Car foundCar = carCollection.getCar("car6", 1500);

        // Checks that no car is found and empty is returned
        // if so returns true
        if (foundCar == EMPTY){return true;}

        // Returns false if something else is returned
        else{return false;}
    }

    // Function: getCar() (normal case) 
    // Case: Finding cars that don't have collisions
    // Expected result: Each of the cars is equal to 
    //                  what is being looked for
    bool testFindNoCollision(){
        // Creates Table
        CarDB carCollection = CarDB(101, hashCode, DOUBLEHASH);

        // Creates the cars
        Car car1 = Car("car1", 1, 1000, true);
        Car car2 = Car("car2", 1, 1100, true);
        Car car3 = Car("car3", 1, 1200, true);
        Car car4 = Car("car4", 1, 1300, true);
        Car car5 = Car("car5", 1, 1400, true);

        carCollection.insert(car1);
        carCollection.insert(car2);
        carCollection.insert(car3);
        carCollection.insert(car4);
        carCollection.insert(car5);

        // Checks if the car found is what is actually being looked for
        if (carCollection.getCar(car1.getModel(), car1.getDealer()) == car1 and
            carCollection.getCar(car2.getModel(), car2.getDealer()) == car2 and
            carCollection.getCar(car3.getModel(), car3.getDealer()) == car3 and
            carCollection.getCar(car4.getModel(), car4.getDealer()) == car4 and
            carCollection.getCar(car5.getModel(), car5.getDealer()) == car5
        ){return true;}

        // Returns false as cars insert into the wrong buckets
        else{return false;}
    }

    // Function: getCar() (edge case) 
    // Case: Finding cars that have been insert with 
    //       quadratic probing due to collisions
    // Expected result: Each of the cars is equal to 
    //                  what is being looked for
    bool testFindWithDoubleHashProbing(){
        // Creates Table
        CarDB carCollection = CarDB(101, hashCode, DOUBLEHASH);

        // Creates the cars
        Car car1 = Car("car1", 1, 1000, true);
        Car car2 = Car("car1", 1, 1100, true);
        Car car3 = Car("car1", 1, 1200, true);
        Car car4 = Car("car1", 1, 1300, true);
        Car car5 = Car("car1", 1, 1400, true);

        carCollection.insert(car1);
        carCollection.insert(car2);
        carCollection.insert(car3);
        carCollection.insert(car4);
        carCollection.insert(car5);

        // Checks if the car found is what is actually being looked for
        if (carCollection.getCar(car2.getModel(), car2.getDealer()) == car2 and
            carCollection.getCar(car3.getModel(), car3.getDealer()) == car3 and
            carCollection.getCar(car4.getModel(), car4.getDealer()) == car4 and
            carCollection.getCar(car5.getModel(), car5.getDealer()) == car5
        ){return true;}

        // Returns false as cars insert into the wrong buckets
        else{return false;}
    }

    // Function: getCar() (edge case) 
    // Case: Finding cars that have been insert with 
    //       double hash probing due to collisions
    // Expected result: Each of the cars is equal to 
    //                  what is being looked for
    bool testFindWithQuadraticProbing(){
        // Creates Table
        CarDB carCollection = CarDB(101, hashCode, QUADRATIC);

        // Creates the cars 
        Car car1 = Car("car1", 1, 1000, true);
        Car car2 = Car("car1", 1, 1100, true);
        Car car3 = Car("car1", 1, 1200, true);
        Car car4 = Car("car1", 1, 1300, true);
        Car car5 = Car("car1", 1, 1400, true);

        // Inserts the cars
        carCollection.insert(car1);
        carCollection.insert(car2);
        carCollection.insert(car3);
        carCollection.insert(car4);
        carCollection.insert(car5);

        // Checks if the car found is what is actually being looked for
        if (carCollection.getCar(car2.getModel(), car2.getDealer()) == car2 and
            carCollection.getCar(car3.getModel(), car3.getDealer()) == car3 and
            carCollection.getCar(car4.getModel(), car4.getDealer()) == car4 and
            carCollection.getCar(car5.getModel(), car5.getDealer()) == car5
        ){return true;}

        // Returns false as cars insert into the wrong buckets
        else{return false;}
    }

    // Function: remove (normal case)
    // Case: Removing nodes that have not collided
    // Expected result: Cars are removed are tagged as so
    bool testRemoveNoCollision(){
        // Creates Table
        CarDB carCollection = CarDB(101, hashCode, DOUBLEHASH);

        // Creates the Cars
        Car car1 = Car("car1", 1, 1000, true);
        Car car2 = Car("car2", 1, 1100, true);
        Car car3 = Car("car3", 1, 1200, true);
        Car car4 = Car("car4", 1, 1300, true);
        Car car5 = Car("car5", 1, 1400, true);
        Car car6 = Car("car6", 1, 1500, true);
        Car car7 = Car("car7", 1, 1600, true);
        Car car8 = Car("car8", 1, 1700, true);
        Car car9 = Car("car9", 1, 1800, true);
        Car car10 = Car("car10", 1, 1900, true);

        // Inserts the cars
        carCollection.insert(car1);
        carCollection.insert(car2);
        carCollection.insert(car3);
        carCollection.insert(car4);
        carCollection.insert(car5);
        carCollection.insert(car6);
        carCollection.insert(car7);
        carCollection.insert(car8);
        carCollection.insert(car9);
        carCollection.insert(car10);

        // Removes the node
        carCollection.remove(car1);
        carCollection.remove(car2);
        carCollection.remove(car3);
        carCollection.remove(car4);
        carCollection.remove(car5);

        // Checks that mathematically calculated removed 
        // cars are tagged as empty
        if (carCollection.m_currentTable[99].getUsed() == false and
            carCollection.m_currentTable[100].getUsed() == false and
            carCollection.m_currentTable[0].getUsed() == false and
            carCollection.m_currentTable[1].getUsed() == false and
            carCollection.m_currentTable[2].getUsed() == false
        ){return true;}

        // Returns false as cars insert into the wrong buckets
        else{return false;}
    }

    // Function: remove (edge case)
    // Case: Removing nodes that have collided and
    //       used double hash probing without rehashing
    // Expected result: Cars are removed are tagged as so
    bool testRemoveWithDoubleHashProbing(){
        // Creates Table
        CarDB carCollection = CarDB(101, hashCode, DOUBLEHASH);

        // Creates the Cars
        Car car1 = Car("car1", 1, 1000, true);
        Car car2 = Car("car1", 1, 1100, true);
        Car car3 = Car("car1", 1, 1200, true);
        Car car4 = Car("car1", 1, 1300, true);
        Car car5 = Car("car1", 1, 1400, true);
        Car car6 = Car("car1", 1, 1500, true);
        Car car7 = Car("car1", 1, 1600, true);
        Car car8 = Car("car1", 1, 1700, true);
        Car car9 = Car("car1", 1, 1800, true);
        Car car10 = Car("car1", 1, 1900, true);

        // Inserts the cars
        carCollection.insert(car1);
        carCollection.insert(car2);
        carCollection.insert(car3);
        carCollection.insert(car4);
        carCollection.insert(car5);
        carCollection.insert(car6);
        carCollection.insert(car7);
        carCollection.insert(car8);
        carCollection.insert(car9);
        carCollection.insert(car10);

        // Removes the node
        carCollection.remove(car1);
        carCollection.remove(car2);
        carCollection.remove(car3);
        carCollection.remove(car4);
        carCollection.remove(car5);

        // Checks that mathematically calculated removed 
        // cars are tagged as empty
        if (carCollection.getCar("car1", 1000).getUsed() == false and
            carCollection.getCar("car1", 1100).getUsed() == false and
            carCollection.getCar("car1", 1200).getUsed() == false and
            carCollection.getCar("car1", 1300).getUsed() == false and
            carCollection.getCar("car1", 1400).getUsed() == false
        ){return true;}

        // Returns false as cars insert into the wrong buckets
        else{return false;}
    }

    // Function: remove (edge case)
    // Case: Removing nodes that have collided and
    //       used quadratic probing without rehashing
    // Expected result: Cars are removed are tagged as so
    bool testRemoveWithQuadraticProbing(){
        // Creates Table
        CarDB carCollection = CarDB(101, hashCode, QUADRATIC);

        // Creates the Cars
        Car car1 = Car("car1", 1, 1000, true);
        Car car2 = Car("car1", 1, 1100, true);
        Car car3 = Car("car1", 1, 1200, true);
        Car car4 = Car("car1", 1, 1300, true);
        Car car5 = Car("car1", 1, 1400, true);
        Car car6 = Car("car1", 1, 1500, true);
        Car car7 = Car("car1", 1, 1600, true);
        Car car8 = Car("car1", 1, 1700, true);
        Car car9 = Car("car1", 1, 1800, true);
        Car car10 = Car("car1", 1, 1900, true);

        // Inserts the cars
        carCollection.insert(car1);
        carCollection.insert(car2);
        carCollection.insert(car3);
        carCollection.insert(car4);
        carCollection.insert(car5);
        carCollection.insert(car6);
        carCollection.insert(car7);
        carCollection.insert(car8);
        carCollection.insert(car9);
        carCollection.insert(car10);

        // Removes the node
        carCollection.remove(car1);
        carCollection.remove(car2);
        carCollection.remove(car3);
        carCollection.remove(car4);
        carCollection.remove(car5);

        // Checks that mathematically calculated removed 
        // cars are tagged as empty
        if (carCollection.getCar("car1", 1000).getUsed() == false and
            carCollection.getCar("car1", 1100).getUsed() == false and
            carCollection.getCar("car1", 1200).getUsed() == false and
            carCollection.getCar("car1", 1300).getUsed() == false and
            carCollection.getCar("car1", 1400).getUsed() == false
        ){return true;}

        // Returns false as cars insert into the wrong buckets
        else{return false;}
    }

    // Function: insert (edge case)
    // Case: Enough cars are input to trigger rehash
    // Expected result: Rehash is triggered so m_current
    //                  cap increases
    bool testInsertRehashTriggered(){
        // Creates Table
        CarDB carCollection = CarDB(101, hashCode, DOUBLEHASH);

        // Inserts the cars
        for (int i = 1; i < 60;i++){
            carCollection.insert(Car("car", 1, 1000 + i, false));
        }

        // Checks if rehash has started if so returns true
        if (carCollection.m_currentCap > 101){return true;}

        // Otherwise eturns false as cars insert into the wrong buckets
        else{return false;}
    }

    // Function: insert (edge case)
    // Case: Enough cars are input to trigger rehash and
    //       rehas is completed
    // Expected result: Rehash is triggered and complete
    //                  So size of current is > 51
    bool testInsertRehashComplete(){
        // Creates Table
        CarDB carCollection = CarDB(101, hashCode, DOUBLEHASH);

        // Inserts the cars
        for (int i = 1; i < 60;i++){
            carCollection.insert(Car("car", 1, 1000 + i, false));
        }

        // Checks if rehash has started and nodes have been
        // successfully transferred is so returns true
        if (carCollection.m_currentCap > 101 and carCollection.m_currentSize > 51){return true;}

        // Otherwise eturns false as cars insert into the wrong buckets
        else{return false;}
    }

    // Function: remove (normal case)
    // Case: Enough nodes remoeved to trigger a rehash
    // Expected result: Rehashed to create smaller table
    bool testRemoveRehashTriggered(){
        // Creates Table
        CarDB carCollection = CarDB(211, hashCode, DOUBLEHASH);

        // Creates the Cars
        Car car1 = Car("car1", 1, 1000, true);
        Car car2 = Car("car2", 1, 1100, true);
        Car car3 = Car("car3", 1, 1200, true);
        Car car4 = Car("car4", 1, 1300, true);
        Car car5 = Car("car5", 1, 1400, true);
        Car car6 = Car("car6", 1, 1500, true);
        Car car7 = Car("car7", 1, 1600, true);
        Car car8 = Car("car8", 1, 1700, true);
        Car car9 = Car("car9", 1, 1800, true);
        Car car10 = Car("car10", 1, 1900, true);

        // Inserts the cars
        carCollection.insert(car1);
        carCollection.insert(car2);
        carCollection.insert(car3);
        carCollection.insert(car4);
        carCollection.insert(car5);
        carCollection.insert(car6);
        carCollection.insert(car7);
        carCollection.insert(car8);
        carCollection.insert(car9);
        carCollection.insert(car10);

        // Removes nodes
        carCollection.remove(car1);
        carCollection.remove(car2);
        carCollection.remove(car3);
        carCollection.remove(car4);
        carCollection.remove(car6);
        carCollection.remove(car7);
        carCollection.remove(car8);
        carCollection.remove(car9);

        // Checks that rehash has been triggered and size of 
        // the cap has decreased to 101 if so returns true
        if (carCollection.m_currentCap == 101){return true;}

        // Otherwise returns false as rehash has not started
        else{return false;}
    }

    // Function: remove (normal case)
    // Case: Enough nodes remoeved to trigger a rehash
    //       then rehash is complte
    // Expected result: Rehashed to create smaller table
    //                  and transfer complete
    bool testRemoveRehashComplete(){
        // Creates Table
        CarDB carCollection = CarDB(211, hashCode, DOUBLEHASH);

        // Creates the Cars
        Car car1 = Car("car1", 1, 1000, true);
        Car car2 = Car("car2", 1, 1100, true);
        Car car3 = Car("car3", 1, 1200, true);
        Car car4 = Car("car4", 1, 1300, true);
        Car car5 = Car("car5", 1, 1400, true);
        Car car6 = Car("car6", 1, 1500, true);
        Car car7 = Car("car7", 1, 1600, true);
        Car car8 = Car("car8", 1, 1700, true);
        Car car9 = Car("car9", 1, 1800, true);
        Car car10 = Car("car10", 1, 1900, true);

        // Inserts the cars
        carCollection.insert(car1);
        carCollection.insert(car2);
        carCollection.insert(car3);
        carCollection.insert(car4);
        carCollection.insert(car5);
        carCollection.insert(car6);
        carCollection.insert(car7);
        carCollection.insert(car8);
        carCollection.insert(car9);
        carCollection.insert(car10);

        // Removes nodes
        carCollection.remove(car1);
        carCollection.remove(car2);
        carCollection.remove(car3);
        carCollection.remove(car4);
        carCollection.remove(car6);
        carCollection.remove(car7);
        carCollection.remove(car8);
        carCollection.remove(car9);

        // Inserts more nodes to finish hash
        carCollection.insert(Car("car11", 1, 1901, true));
        carCollection.insert(Car("car11", 1, 1902, true));
        carCollection.insert(Car("car11", 1, 1903, true));

        // Checks that rehash has been triggered so size of 
        // the cap has decreased and that rehash is complete
        // so m_old is nulltptr as it has been deallocated
        if (carCollection.m_currentCap == 101 
            and carCollection.m_oldTable == nullptr
        ){return true;}

        // Otherwise returns false as rehash has not been
        // complete
        else{return false;}
    }
};

int main(){
    // Creates tester object
    Tester tester;

    if (tester.testInsertNoCollision()){
        cout << "Insert without collison test case passed" << endl;}
    else{
        cout << "Insert without collision test case failed" << endl;}
    
    if (tester.testFindErrorCase()){
        cout << "Find error case test passed" << endl;}
    else{
        cout << "Find error case test failed" << endl;}

    if (tester.testFindNoCollision()){
        cout << "Find without collision test case passed" << endl;}
    else{
        cout << "Find without collision test case failed" << endl;}
    
    if (tester.testFindWithDoubleHashProbing()){
        cout << "Find with double hash probing test case passed" << endl;}
    else{
        cout << "Find with double hash probing test case failed" << endl;}
    
    if (tester.testFindWithQuadraticProbing()){
        cout << "Find with quadratic probing test case passed" << endl;}
    else{
        cout << "Find with quadrattic probing test case failed" << endl;}

    if (tester.testRemoveNoCollision()){
        cout << "Remove without collision test case passed" << endl;}
    else{
        cout << "Remove without collision test case failed" << endl;}

    if (tester.testRemoveWithDoubleHashProbing()){
        cout << "Remove with double hash probing test case passed" << endl;}
    else{
        cout << "Remove with double hash probing test case failed" << endl;}

    if (tester.testRemoveWithQuadraticProbing()){
        cout << "Remove with quadratic probing test case passed" << endl;}
    else{
        cout << "Remove with quadratic probing test case failed" << endl;}

    if (tester.testInsertRehashTriggered()){
        cout << "Insert triggered rehash test case passed" << endl;}
    else{
        cout << "Insert triggered rehash test case passed" << endl;}

    if (tester.testInsertRehashComplete()){
        cout << "Insert triggered rehash completed test case passed" << endl;}
    else{
        cout << "Insert triggered rehash completed test case passed" << endl;}

    if (tester.testRemoveRehashTriggered()){
        cout << "Remove triggered rehash test case passed" << endl;}
    else{
        cout << "Remove triggered rehash test case passed" << endl;}

    if (tester.testRemoveRehashComplete()){
        cout << "Remove triggered rehash completed test case passed" << endl;}
    else{
        cout << "Remove triggered rehash completed test case passed" << endl;}

}

// Implements the hash function
unsigned int hashCode(const string str){
   unsigned int val = 0 ;
   const unsigned int thirtyThree = 33 ;  // magic number from textbook
   for (unsigned int i = 0 ; i < str.length(); i++)
      val = val * thirtyThree + str[i] ;
   return val ;
}



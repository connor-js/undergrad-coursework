#include "bingo.h"
#include <iostream>

class Tester {
public:
    // Function: Bingo::Bingo()
    // Case: Constructor with invalid parameters
    // Expected result: Object is created with default values
    bool testConstructorErrorCase() {
        Bingo bingo(-5, -10, 11, 85);
        if (bingo.m_numRows == 0 && bingo.m_numCols == 0){return true;}
        else{return false;}
    }

    // Function: Bingo::Bingo()
    // Case: Constructor used with valid parameters
    // Expected result: Object is created with m_numRows set to 10 and m_numCols set to 5 etc...
    bool testConstructorNormalCase() {
        Bingo bingo(10, 5, 11, 85);
        if (bingo.m_numRows == 10 && bingo.m_numCols == 5){
            bingo.dumpCard();
            return true;}

        else{return false;}
    }

    // Function: Bingo::reCreateCard()
    // Case: Card tries to be created with invalid parameters
    // Expected result: Empty object is created represented by false return
    bool testReCreateCardErrorCase() {
        Bingo bingo;
        if (bingo.reCreateCard(-10, -5, 11, 85) == false){return true;}
        else{return false;}
    }

    // Function: Bingo::reCreateCard()
    // Case: Card is created m_numRows set to 10 and m_numCols set to 5 etc...
    // Expected result: Filled object is returned represented by true return
    bool testReCreateCardNormalCase() {
        Bingo bingo;
        bool test = bingo.reCreateCard(10, 5, 1, 75);
        bingo.dumpCard();
        return test;
   }

    // Function: Bingo::initCard()
    // Case: bingo card cells are initiallised for empty object
    // Expected result: does nothing but return false as it recognises empty object
    bool testInitCardErrorCase() {
        Bingo bingo;
        if (bingo.initCard() == false){return true;}
        else {return false;}
    }

    // Function: Bingo::initCard()
    // Case: bingo card cells are initiallised for valid object
    // Expected result: Card cells is succussfully filled in and this 
    //                  is signalled by true return
    bool testInitCardNormalCase() {
        Bingo bingo(5, 5, 11, 85);
        return bingo.initCard();
   }

    // Function: Bingo::play() via 
    // Case: invalid object with too little balls to play tries to play
    // Expected result: -1 is returned
    bool testPlayErrorCase() {
        Bingo bingo(5, 5, 11, 85);
        return bingo.initCard();
        std::vector<int> balls = {21, 12, 13, 14, 15};
        if (bingo.play(5, balls) == -1){return true;}
        else {return false;}
   }

    // Function: Bingo::play()
    // Case: play is called with a valid bingo object
    // Expected result: number that is not -1 (error number)
    //                  that signals amount of attempt
    bool testPlayNormalCase() {
        Bingo bingo(5, 5, 11, 85);
        bingo.initCard();
        vector<int> balls = bingo.drawBalls();
        int hits = bingo.play(balls.size(), balls);
        if (hits != -1){return true;}
        else {return false;}
    }

    // Function: Bingo::operator=()
    // Case: Deep copy is created of empty object
    // Expected result: Function recognised rhs is empty and does not change.
    bool testAssignmentOperatorEdgeCase() {
        Bingo bingo1(5, 5, 11, 85);
        Bingo bingo2;
        bingo1 = bingo2;
        if (bingo1.m_maxBallVal == 85){return true;}
        else{return false;}
    }

    // Function: Bingo::operator=()
    // Case: Deep copy is created of valid bingo object
    // Expected result: Successful deep copy is created
    bool testAssignmentOperatorNormalCase(){
        Bingo bingo1(5, 5, 11, 85);
        Bingo bingo2(5, 5, 11, 75);
        bingo2 = bingo1;
        if (bingo2.m_maxBallVal == 85){return true;}
        else{return false;}
    }
};

int main() {
    Tester tester;

    if (tester.testConstructorErrorCase()) {
        cout << "Constructor error case test passed" << endl;
    } else {
        cout << "Constructor error case test failed" << endl;
    }

    if (tester.testConstructorNormalCase()) {
        cout << "Constructor normal case test passed" << endl;
    } else {
        cout << "Constructor normal case test failed" << endl;
    }

    if (tester.testReCreateCardErrorCase()) {
        cout << "reCreateCard error case test passed" << endl;
    } else {
        cout << "reCreateCard error case test failed" << endl;
    }

    if (tester.testReCreateCardNormalCase()) {
        std::cout << "reCreateCard normal case test passed" << endl;
    } else {
        cout << "reCreateCard normal case test failed" << endl;
    }

    if (tester.testInitCardErrorCase()) {
        cout << "initCard error case test passed" << endl;
    } else {
        cout << "initCard error case test failed" << endl;
    }

    if (tester.testInitCardNormalCase()) {
        cout << "initCard normal case test passed" << endl;
    } else {
        cout << "initCard normal case test failed" << endl;
    }

    if (tester.testPlayErrorCase()) {
        cout << "play error case test passed" << endl;
    } else {
        cout << "play error case test failed" << endl;
    }

    if (tester.testPlayNormalCase()) {
        cout << "play normal case test passed" << endl;
    } else {
        cout << "play normal case test failed" << endl;
    }

    if (tester.testAssignmentOperatorEdgeCase()) {
        cout << "Assignment operator edge case test passed" << endl;
    } else {
        cout << "Assignment operator edge case test failed" << endl;
    }

    if (tester.testAssignmentOperatorNormalCase()) {
        cout << "Assignment operator normal case test passed" << endl;
    } else {
        cout << "Assignment operator normal case test failed" << endl;
    }

    return 0;
}


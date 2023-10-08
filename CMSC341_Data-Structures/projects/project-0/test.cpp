#include "bingo.h"
int main(){
    // Needed variables
    vector<int> testing;

    cout << "TEST 1: Constructor" << endl;
    Bingo obj0;
    cout << "TEST END" << endl;

    cout << "TEST 2: Overloaded Constructor" << endl;
    Bingo obj1(CARDROWS,CARDCOLS,MINVAL,MAXVAL);
    cout << "TEST END" << endl;
    obj1.dumpCard();
    cout << "DUMP END" << endl;

    cout << "TEST 3: initCard" << endl;
    cout << obj1.initCard() << endl;
    cout << "TEST END" << endl;
    obj1.dumpCard();
    cout << "DUMP END" << endl;

    cout << "TEST 4: drawBalls" << endl;
    testing = obj1.drawBalls();
    cout << "TEST END" << endl;
    obj1.dumpCard();
    cout << "DUMP END" << endl;

    cout << "TEST 5: clear" << endl;
    obj1.clear();

    cout << "TEST 6: reCreateCard" << endl;
    cout << obj1.reCreateCard(CARDROWS,CARDCOLS,MINVAL,MAXVAL) << endl;

    cout << "TEST 7: operaotr= overload" << endl;
    obj0 = obj1;

    cout << "Test 9: play" << endl;
    cout << obj1.play(BALLS, testing) << endl;
}
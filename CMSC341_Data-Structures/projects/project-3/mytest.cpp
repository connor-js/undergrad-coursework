#include "satnet.h"
#include <math.h>
#include <algorithm>
#include <random>
#include <vector>

// Implements pre-made random
enum RANDOM {UNIFORMINT, UNIFORMREAL, NORMAL, SHUFFLE};
class Random {
public:
    Random(int min, int max, RANDOM type=UNIFORMINT, int mean=50, int stdev=20) : m_min(min), m_max(max), m_type(type)
    {
        if (type == NORMAL){
            //the case of NORMAL to generate integer numbers with normal distribution
            m_generator = std::mt19937(m_device());
            //the data set will have the mean of 50 (default) and standard deviation of 20 (default)
            //the mean and standard deviation can change by passing new values to constructor 
            m_normdist = std::normal_distribution<>(mean,stdev);
        }
        else if (type == UNIFORMINT) {
            //the case of UNIFORMINT to generate integer numbers
            // Using a fixed seed value generates always the same sequence
            // of pseudorandom numbers, e.g. reproducing scientific experiments
            // here it helps us with testing since the same sequence repeats
            m_generator = std::mt19937(10);// 10 is the fixed seed value
            m_unidist = std::uniform_int_distribution<>(min,max);
        }
        else if (type == UNIFORMREAL) { //the case of UNIFORMREAL to generate real numbers
            m_generator = std::mt19937(10);// 10 is the fixed seed value
            m_uniReal = std::uniform_real_distribution<double>((double)min,(double)max);
        }
        else { //the case of SHUFFLE to generate every number only once
            m_generator = std::mt19937(m_device());
        }
    }
    void setSeed(int seedNum){
        // we have set a default value for seed in constructor
        // we can change the seed by calling this function after constructor call
        // this gives us more randomness
        m_generator = std::mt19937(seedNum);
    }

    void getShuffle(vector<int> & array){
        // the user program creates the vector param and passes here
        // here we populate the vector using m_min and m_max
        for (int i = m_min; i<=m_max; i++){
            array.push_back(i);
        }
        shuffle(array.begin(),array.end(),m_generator);
    }

    void getShuffle(int array[]){
        // the param array must be of the size (m_max-m_min+1)
        // the user program creates the array and pass it here
        vector<int> temp;
        for (int i = m_min; i<=m_max; i++){
            temp.push_back(i);
        }
        std::shuffle(temp.begin(), temp.end(), m_generator);
        vector<int>::iterator it;
        int i = 0;
        for (it=temp.begin(); it != temp.end(); it++){
            array[i] = *it;
            i++;
        }
    }

    int getRandNum(){
        // this function returns integer numbers
        // the object must have been initialized to generate integers
        int result = 0;
        if(m_type == NORMAL){
            //returns a random number in a set with normal distribution
            //we limit random numbers by the min and max values
            result = m_min - 1;
            while(result < m_min || result > m_max)
                result = m_normdist(m_generator);
        }
        else if (m_type == UNIFORMINT){
            //this will generate a random number between min and max values
            result = m_unidist(m_generator);
        }
        return result;
    }

    double getRealRandNum(){
        // this function returns real numbers
        // the object must have been initialized to generate real numbers
        double result = m_uniReal(m_generator);
        // a trick to return numbers only with two deciaml points
        // for example if result is 15.0378, function returns 15.03
        // to round up we can use ceil function instead of floor
        result = std::floor(result*100.0)/100.0;
        return result;
    }
    
    private:
    int m_min;
    int m_max;
    RANDOM m_type;
    std::random_device m_device;
    std::mt19937 m_generator;
    std::normal_distribution<> m_normdist;//normal distribution
    std::uniform_int_distribution<> m_unidist;//integer uniform distribution
    std::uniform_real_distribution<double> m_uniReal;//real uniform distribution
};

// Implements the tester
class Tester {
public:
    //****************************HELPER FUNCTIONS***********************************
    // Name: checkIfSatNetBalanceRec
    // Desc: Function that goes through tree checking for any unbalanced nodes
    // Preconditions: Tree exists to be acessed, even if empty
    // Postconditions: Signals there is an unbalanced node and tree is unbalanced
    bool checkIfSatNetBalanceRec(Sat* currentNode, SatNet &satelliteNet){
        // Base case for when you have reached leaf node
        if (currentNode == nullptr) {
            return true;
        }

        // Check the balance of the left subtree
        if (!checkIfSatNetBalanceRec(currentNode->getLeft(), satelliteNet)){
            return false;
        }

        // Get the balance factor and check for imbalance
        int balanceFactor = satelliteNet.getBalanceFactor(currentNode);
        if (balanceFactor > 1 or balanceFactor < -1) {
            return false;
        }

        // Check the balance of the right subtree
        if (!checkIfSatNetBalanceRec(currentNode->getRight(), satelliteNet)){
            return false;
        }

        // If reached then everything is balanced so returns true
        return true;
    }

    // Name: checkIDExists
    // Desc: Function that loops through a list checking if id is already in
    // Preconditions: Vector exists (can be empty)
    // Postconditions: Returns true or false depending on if id already exists
    bool checkIDExists(const vector<int>& usedIDs, int id){
        // Retutns true if found and false if not
        return find(usedIDs.begin(), usedIDs.end(), id) != usedIDs.end();
    }

    // Name: fillSatNet
    // Desc: Function takes empty Satnet and fills it with valid random satellites
    // Preconditions: Satellite exists and number of nodes is specified
    // Postconditions: Fills Satnet with the satellites
    vector<int> fillSatNet(SatNet &satteliteNetToBeFilled, int numOfSattelites){
        // Preps for random numbers to be generated
        Random idGen(MINID,MAXID);
        Random inclinGen(0,3); 
        Random altGen(0,3); 

        // creates 
        vector<int> usedIDs;
        int id;

        // Runs for the amount of sattelites being created
        for(int i = 0; i < numOfSattelites; i++){
            // Generates id
            id = idGen.getRandNum();

            // Checks that sattellite doesen't already exist
            if(checkIDExists(usedIDs, id) == false){
                // Adds the id to used id vector
                usedIDs.push_back(id);

                // Generates satellite with random attributes
                Sat newSatellite(id,
                                static_cast<ALT>(altGen.getRandNum()),
                                static_cast<INCLIN>(inclinGen.getRandNum()));
                
                // Inserts the satellite to the net
                satteliteNetToBeFilled.insert(newSatellite);
            }
        }

        // Returns the used ID's
        return usedIDs;
    }

    // Name: sampleTimeMeasurementInsertion
    // Desc: Number passed through and time it takes to insert that many nodes is found
    // Preconditions: Satellite net exists to be inserted to (can be empty) 
    // Postconditions: Returns the time it took to peform insertions
    double sampleTimeMeasurementInsertion(SatNet &satelliteNet, int numberOfNodes){
        // Defines needed variables
        double timeTaken;
        clock_t startTime;
        clock_t stopTime;

        // Starts the time
        startTime = clock();

        // Inserts all of the nodes
        fillSatNet(satelliteNet, numberOfNodes);

        // Stops the time
        stopTime = clock();

        // Calculates and returns the time it took
        timeTaken = stopTime - startTime;

        // Converts time to seconds and returns
        double measureTime = timeTaken/CLOCKS_PER_SEC;
        return measureTime;
    }

    // Name: sampleTimeMeasurementDeletion
    // Desc: Number passed through and time it takes to insert that many nodes is found
    // Preconditions: Satellite net exists to be inserted to (can be empty) 
    // Postconditions: Returns the time it took to peform insertions
    double sampleTimeMeasurementDeletion(SatNet &satelliteNet, int numberOfNodesDeleted){
        // Defines needed variables
        double timeTaken;
        clock_t startTime;
        clock_t stopTime;

        // Creates Satnet and inserts satellites
        SatNet testSatteliteNet;
        vector<int> idList = fillSatNet(testSatteliteNet, (numberOfNodesDeleted * 2));

        // Starts the time
        startTime = clock();

        // Loops through deleteing selected amount of nodes
        for (int i=0; i < (numberOfNodesDeleted); i++){
            testSatteliteNet.remove(idList[i]);
        }

        // Stops the time
        stopTime = clock();

        // Calculates and returns the time it took
        timeTaken = stopTime - startTime;

        // Converts time to seconds and returns
        double measureTime = timeTaken/CLOCKS_PER_SEC;
        return measureTime;
    }

    //****************************TESTER FUNCTIONS***********************************
    // Function: SatNet (default constructor)
    // Case: A default satellite is created
    // Expected result: The tree is created empty with a nullptr
    bool testConstructorNormalCase(){
        // Creates Satnet and inserts a sateelits
        SatNet testSatteliteNet;

        // Checks if sattelite net has been created
        if (testSatteliteNet.m_root == nullptr){return true;}
        else{return false;}
    }

    // Function: clear()
    // Case: An valid sattelite net with one satellite is cleared
    // Expected result: cleared so satellite can no longer be found
    //                  and root has become a nullptr
    bool testClearNormalCase(){
        // Creates Satnet and inserts a sateelits
        SatNet testSatteliteNet;
        testSatteliteNet.insert(Sat(10001));
        testSatteliteNet.clear();

        // Checks if sattelite net has been succesfully cleared and
        // root set to nullptr 
        if (testSatteliteNet.findSatellite(10001) == false and
            testSatteliteNet.m_root == nullptr
        ){return true;}
        else{return false;}
    }
    
    
    // Function: insert(const Sat& satellite)
    // Case: An valid sattelite is inserted
    // Expected result: Object is inserted into net
    //                  and can be found with findSattelite
    bool testInsertionNormalCase(){
        // Creates Satnet and inserts a sateelits
        SatNet testSatteliteNet;
        testSatteliteNet.insert(Sat(10001));

        // Checks if sattelite has been input
        if (testSatteliteNet.findSatellite(10001)){return true;}
        else{return false;}
    }

    // Function: insert(const Sat& satellite)
    // Case: An edge case of duplicate sattelite is inserted
    // Expected result: Nothing happens and duplicates is not
    //                  created in the tree
    bool testInsertionEdgeCase(){
        // Creates Satnet and inserts a sateelits
        SatNet testSatteliteNet;
        testSatteliteNet.insert(Sat(10001));
        testSatteliteNet.insert(Sat(10001));

        // Checks how many satellites have inclin 1, should only
        // be one as other node should not have been inserted
        if (testSatteliteNet.countSatellites(DEFAULT_INCLIN) == 1){return true;}
        else{return false;}
    }

    // Function: insert(const Sat& satellite)
    // Case: An error case where trying to insert default satellite
    // Expected result: Nothing happens and duplicates is not
    //                  created in the tree
    bool testInsertionErrorCase(){
        // Creates Satnet and inserts a sateelits
        SatNet testSatteliteNet;
        testSatteliteNet.insert(Sat());

        // Checks how many satellites have inclin 1, as it should
        // be 0 i.e default satellite was not implemented
        if (testSatteliteNet.countSatellites(DEFAULT_INCLIN) == 0){return true;}
        else{return false;}
    }

    // Function: insert(const Sat& satellite)
    // Case: Tests balance after 400 nodes inerted
    // Expected result: Everything has a balance factor < 2
    bool testInsertionBalance(){
        // Creates Satnet and inserts satellites
        SatNet testSatteliteNet;
        vector<int> idList = fillSatNet(testSatteliteNet, 400);

        // Checks if the tree is unbalanced by returning result
        // of the recursive check
        return checkIfSatNetBalanceRec(testSatteliteNet.m_root, testSatteliteNet);
    }

    // Function: remove(int id)
    // Case: An valid sattelite node is deleted
    // Expected result: Object is removed from the net
    //                  and cannot be found with findSattelite
    bool testRemoveNormalCase(){
        // Creates Satnet and inserts then removes from net
        SatNet testSatteliteNet;
        testSatteliteNet.insert(Sat(10001));
        testSatteliteNet.remove(10001);

        // Checks if sattelite has been removed
        if (testSatteliteNet.findSatellite(10001)){return false;}
        else{return true;}
    }

    // Function: remove(int id)
    // Case: Tries to remove node that doesen't exist (same as
    //       as removing from empty tree) 
    // Expected result: Nothing happens at all (i.e no deltetion)
    bool testRemoveEdgeCase(){
        // Creates Satnet and inserts then removes from net
        SatNet testSatteliteNet;
        testSatteliteNet.insert(Sat(10001));
        testSatteliteNet.remove(10000);

        // Checks if only node has been removed when it shouldn't have
        if (testSatteliteNet.findSatellite(10001)){return true;}
        else{return false;}
    }

    // Function: remove(int id)
    // Case: Tests balance after 400 nodes inserted and 200 deleted
    // Expected result: Everything has a balance factor < 2
    bool testRemoveBalance(){
        // Creates Satnet and inserts satellites
        SatNet testSatteliteNet;
        vector<int> idList = fillSatNet(testSatteliteNet, 400);

        // Loops through vector using id to delete half of nodes
        for (unsigned int i=0; i < ((idList.size())/2); i++){
            testSatteliteNet.remove(idList[i]);
        }

        // Checks if the tree is unbalanced by returning result
        // of the recursive check
        return checkIfSatNetBalanceRec(testSatteliteNet.m_root, testSatteliteNet);
    }

    // Function: removeDeorbited()
    // Case: Tree with 2 deorbited and once active has deorbited removed
    // Expected result: Deorbited satellites are removed whilst active is kept
    bool testRemoveDeorbited(){
        // Creates satellite net
        SatNet testSatteliteNet;

        // Creates satellite one
        Sat satelliteOne(12345);
        satelliteOne.setState(DEORBITED);

        // Creates satellite two
        Sat satelliteTwo(10000);
        satelliteTwo.setState(DEORBITED);

        // Creates satellite three
        Sat satelliteThree(11111);
        satelliteThree.setState(ACTIVE);

        // Inserts satellites
        testSatteliteNet.insert(satelliteOne);
        testSatteliteNet.insert(satelliteTwo);
        testSatteliteNet.insert(satelliteThree);

        // Removes all of the deorbited functon
        testSatteliteNet.removeDeorbited();

        // Returns true if there is only one satellite remaining
        // as the two deorbited have been removed
        if (testSatteliteNet.countSatellites(DEFAULT_INCLIN) == 1){return true;}
        else{return false;}
    }
    
    // Function: countSatellites(INCLIN degree)
    // Case: Finds 
    // Expected result: Returns false as satellite not found
    bool testCountSatellites(){
        // Creates satellite net
        SatNet testSatteliteNet;

        // Inserts satellites
        testSatteliteNet.insert(10000);
        testSatteliteNet.insert(11111);
        testSatteliteNet.insert(12345);

        // Inserts satellite with different incline
        Sat newSatellite(54321);
        newSatellite.setInclin(I70);
        testSatteliteNet.insert(newSatellite);

        // Returns true if function correctly counts only three
        // satellites with default incline
        if (testSatteliteNet.countSatellites(DEFAULT_INCLIN) == 3){return true;}
        else{return false;}
    }

    // Function: findSatellite(int id)
    // Case: Searching for satellite that exists in tree
    // Expected result: Returns false as satellite not found
    bool testFindSatelliteNormalCase(){
        // Creates satellite net
        SatNet testSatteliteNet;

        // Inserts satellites
        testSatteliteNet.insert(10000);
        testSatteliteNet.insert(11111);
        testSatteliteNet.insert(12345);

        // Returns true if satellite is found and false if not
        if (testSatteliteNet.findSatellite(12345)){return true;}
        else{return false;}
    }

    // Function: findSatellite(int id)
    // Case: Searching for satellite that doesent exist in tree
    // Expected result: Returns true as satellite is found
    bool testFindSatelliteErrorCase(){
        // Creates satellite net
        SatNet testSatteliteNet;

        // Inserts satellites
        testSatteliteNet.insert(10000);
        testSatteliteNet.insert(11111);
        testSatteliteNet.insert(12345);

        // Returns true if satellite is found and false if not
        if (testSatteliteNet.findSatellite(54321)){return false;}
        else{return true;}
    }

    // Function: operator=(const SatNet & rhs)
    // Case: Testing valid case where filled tree is set to another
    // Expected result: Removes everything in current tree and copies
    //                  other successfully whilst staying balanced
    bool testOverloadedEqualsNormalCase(){
        // Creates satellite net
        SatNet testSatteliteNet;
        SatNet testSatteliteNet2;

        // Inserts satellites
        testSatteliteNet.insert(10000);
        testSatteliteNet.insert(10001);
        testSatteliteNet.insert(10010);
        testSatteliteNet.insert(10011);
        testSatteliteNet.insert(10100);
        testSatteliteNet.insert(10101);
        testSatteliteNet2.insert(88888);

        // Sets them equal to eachother
        testSatteliteNet2 = testSatteliteNet;

        // Returns true if satellite net sucesfully copied and
        // old satellite net removed
        if (
            testSatteliteNet2.findSatellite(10000) and
            testSatteliteNet2.findSatellite(10001) and
            testSatteliteNet2.findSatellite(10010) and
            testSatteliteNet2.findSatellite(10011) and
            testSatteliteNet2.findSatellite(10100) and
            testSatteliteNet2.findSatellite(10101) and
            testSatteliteNet2.findSatellite(88888) == false and
            checkIfSatNetBalanceRec(testSatteliteNet2.m_root, testSatteliteNet2)
        ){return true;}
        else{return false;}
    }

    // Function: operator=(const SatNet & rhs)
    // Case: Testing error case where filled tree is set to itself
    // Expected result: Nothing happens code just skips assignment 
    //                  and make no changes
    bool testOverloadedEqualsErrorCase(){
        // Creates satellite net
        SatNet testSatteliteNet;

        // Inserts satellites
        testSatteliteNet.insert(10000);
        testSatteliteNet.insert(10001);
        testSatteliteNet.insert(10010);
        testSatteliteNet.insert(10011);
        testSatteliteNet.insert(10100);
        testSatteliteNet.insert(10101);

        // Sets satellite net eqaul to itself
        testSatteliteNet = testSatteliteNet;

        // Returns true if satellite net remains unchangged and false if not
        if (
            testSatteliteNet.findSatellite(10000) and
            testSatteliteNet.findSatellite(10001) and
            testSatteliteNet.findSatellite(10010) and
            testSatteliteNet.findSatellite(10011) and
            testSatteliteNet.findSatellite(10100) and
            testSatteliteNet.findSatellite(10101) and
            checkIfSatNetBalanceRec(testSatteliteNet.m_root, testSatteliteNet)
        ){return true;}
        else{return false;}
    }

    // Function: insert(const Sat& satellite)
    // Case: Testing case to see if time takes to insert 2000 satellites
    //       matches that of AVL tree which is 1.1 times 1000 satellites
    //       i.e it has the correct time signature
    // Expected result: Time for 2000 inserts approximates to around 1.1 
    //                  times 1000
    bool testInsertionPeformance(){
        // Creates satellite nets and time tracker
        SatNet oneThousandNodeSatelliteNet;
        SatNet twoThousandNodeSatelliteNet;

        // Keeps track of the time for inserts
        double timeForOneThousandInserts = sampleTimeMeasurementInsertion(oneThousandNodeSatelliteNet, 1000);
        double timeForTwoThousandInserts = sampleTimeMeasurementInsertion(twoThousandNodeSatelliteNet, 2000);

        // Calculates whether times match O(logn) prediction
        // Calculates how much more time 2000 insert takes
        int amountMore = timeForTwoThousandInserts/(2*timeForOneThousandInserts);

        // Calculates whether times match O(logn) predictin with error buffer
        // and returns true if it does, otherwise returns false
        if (amountMore >= 0.7 and amountMore <= 1.5){return true;}
        else{return false;}
    }

    // Function: remove(int id)
    // Case: Testing case to see if time takes to delete 2000 satellites
    //       matches that of AVL tree which is 1.1 times 1000 satellites
    //       i.e it has the correct time signature
    // Expected result: Time for 2000 delete approximates to around 1.1 
    //                  times 1000
    bool testRemovePeformance(){
        // Creates satellite nets and time tracker
        SatNet oneThousandNodeDeleteSatelliteNet;
        SatNet twoThousandNodeDeleteSatelliteNet;

        // Keeps track of the time for inserts
        double timeForOneThousandDeletes = sampleTimeMeasurementInsertion(oneThousandNodeDeleteSatelliteNet, 1000);
        double timeForTwoThousandDeletes = sampleTimeMeasurementInsertion(twoThousandNodeDeleteSatelliteNet, 2000);

        // Calculates whether times match O(logn) prediction
        // Calculates how much more time 2000 insert takes
        int amountMore = timeForTwoThousandDeletes/(2*timeForOneThousandDeletes);

        // Calculates whether times match O(logn) predictin with error buffer
        // and returns true if it does, otherwise returns false
        if (amountMore >= 0.7 and amountMore <= 1.5){return true;}
        else{return false;}
    }
};

int main(){
    // Creates tester object
    Tester tester;

    // Runs through testing for constructor
    if (tester.testConstructorNormalCase()){
        cout << "Constructor normal case testing passed" << endl;}
    else{
        cout << "Constructor normal case testing failed" << endl;}

    // Runs through testing for clear
    if (tester.testClearNormalCase()){
        cout << "Clear function normal case testing passed" << endl;}
    else{
        cout << "Clear function normal casetesting failed" << endl;}

    // Runs through testing for insertion normal case
    if (tester.testInsertionNormalCase()){
        cout << "Insertion normal case testing passed" << endl;}
    else{
        cout << "Insertion normal case testing failed" << endl;}
    
    // Runs through testing for insertion edge case where
    // a duplicate satellite tries to be added
    if (tester.testInsertionEdgeCase()){
        cout << "Insertion edge case testing passed" << endl;}
    else{
        cout << "Insertion edge case testing failed" << endl;}

    // Runs through testing insertion for error case where
    // a default satellite tries to be added
    if (tester.testInsertionErrorCase()){
        cout << "Insertion error case testing passed" << endl;}
    else{
        cout << "Insertion error case testing failed" << endl;}

    // Runs through balance check after inserting over 300 nodes
    if (tester.testInsertionBalance()){
        cout << "Insertion balance test passed" << endl;}
    else{
        cout << "Insertion balance test failed" << endl;}

    // Runs through testing for remove normal case
    if (tester.testRemoveNormalCase()){
        cout << "Remove normal case testing passed" << endl;}
    else{
        cout << "Remove normal case testing failed" << endl;}

    // Runs through testing for remove edge case
    if (tester.testRemoveEdgeCase()){
        cout << "Remove edge case testing passed" << endl;}
    else{
        cout << "Remove edge case testing failed" << endl;}

    // Runs through balance check after inserting over 300 nodes
    // and deleting half
    if (tester.testRemoveBalance()){
        cout << "Remove balance testing passed" << endl;}
    else{
        cout << "Remove balance testing failed" << endl;}

    // Runs through test to see if deorbited works
    if (tester.testRemoveDeorbited()){
        cout << "Remove deorbited testing passed" << endl;}
    else{
        cout << "Remove deorbited testing failed" << endl;}
    
    // Runs through test to see if count satellites works
    if (tester.testCountSatellites()){
        cout << "Count satellite function testing passed" << endl;}
    else{
        cout << "Find satellite function testing failed" << endl;}

    // Runs through test to see if find satellite normal case works
    if (tester.testFindSatelliteNormalCase()){
        cout << "Find satellite normal case testing passed" << endl;}
    else{
        cout << "Find satellite normal case testing failed" << endl;}

    // Runs through test to see if find satellite
    // error case works
    if (tester.testFindSatelliteErrorCase()){
        cout << "Find satellite error case testing passed" << endl;}
    else{
        cout << "Find satellite error case testing failed" << endl;}

    // Runs through test to see overloaded equals operator works for
    // a normal case
    if (tester.testOverloadedEqualsNormalCase()){
        cout << "Overloaded equals operator normal case testing passed" << endl;}
    else{
        cout << "Overloaded equals operator normal case testing failed" << endl;}

    // Runs through test to see overloaded equals operator works for
    // error case when being set to itself
    if (tester.testOverloadedEqualsErrorCase()){
        cout << "Overloaded equals operator error case testing passed" << endl;}
    else{
        cout << "Overloaded equals operator error case testing failed" << endl;}

    // Runs through test to matches expected peformance for insertion
    if (tester.testInsertionPeformance()){
        cout << "Insertion peformance testing passed" << endl;}
    else{
        cout << "Insertion peformance testing failed" << endl;}

    // Runs through test to matches expected peformance for deletion
    if (tester.testRemovePeformance()){
        cout << "Remove peformance testing passed" << endl;}
    else{
        cout << "Remove peformance testing failed" << endl;}
}
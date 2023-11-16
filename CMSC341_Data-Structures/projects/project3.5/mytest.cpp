#include "pqueue.h"
#include <math.h>
#include <algorithm>
#include <random>
#include <vector>

// Creates name database for testing purposes
const int NUMNAMES = 20;
string nameDB[NUMNAMES] = {
    "Ismail Carter", "Lorraine Peters", "Marco Shaffer", "Rebecca Moss",
    "Lachlan Solomon", "Grace Mclaughlin", "Tyrese Pruitt", "Aiza Green", 
    "Addie Greer", "Tatiana Buckley", "Tyler Dunn", "Aliyah Strong", 
    "Alastair Connolly", "Beatrix Acosta", "Camilla Mayo", "Fletcher Beck",
    "Erika Drake", "Libby Russo", "Liam Taylor", "Sofia Stewart"
};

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

// Implements priority functions
int priorityFn1(const Patient & patient) {
    //this function works with a MAXHEAP
    //priority value is determined based on some criteria
    //priority value falls in the range [115-242]
    //temperature + respiratory + blood pressure
    //the highest priority would be 42+40+160 = 242
    //the lowest priority would be 35+10+70 = 115
    //the larger value means the higher priority
    int priority = patient.getTemperature() + patient.getRR() + patient.getBP();
    return priority;
}

int priorityFn2(const Patient & patient) {
    //this function works with a MINHEAP
    //priority value is determined based on some criteria
    //priority value falls in the range [71-111]
    //nurse opinion + oxygen
    //the highest priority would be 1+70 = 71
    //the lowest priority would be 10+101 = 111
    //the smaller value means the higher priority
    int priority = patient.getOpinion() + patient.getOxygen();
    return priority;
}

class Tester {
public:
    //************************HELPER FUNCTIONS************************
    void insertRanNodes(PQueue& queue, int numOfNodes){
        Random nameGen(0,NUMNAMES-1);
        Random temperatureGen(MINTEMP,MAXTEMP);
        Random oxygenGen(MINOX,MAXOX);
        Random respiratoryGen(MINRR,MAXRR);
        Random bloodPressureGen(MINBP,MAXBP);
        Random nurseOpinionGen(MINOPINION,MAXOPINION);
        for (int i=0;i<numOfNodes;i++){
            Patient patient(nameDB[nameGen.getRandNum()],
                        temperatureGen.getRandNum(),
                        oxygenGen.getRandNum(),
                        respiratoryGen.getRandNum(),
                        bloodPressureGen.getRandNum(),
                        nurseOpinionGen.getRandNum());
            queue.insertPatient(patient);
        }
    }

    bool isMinHeap(Node* root, PQueue& heap){
        // Checks if at leaf or empty and returns true as done
        if (root == nullptr) {
            return true;
        }

        // Checks if left child doesen't follow properties and returns false if so
        if (root->m_left != nullptr and heap.m_priorFunc(root->m_patient) > heap.m_priorFunc(root->m_left->m_patient)){
            return false;
        }

        // Checks if right child doesen't follow properties and returns false if so
        if (root->m_right != nullptr and heap.m_priorFunc(root->m_patient) > heap.m_priorFunc(root->m_right->m_patient)){
            return false;
        }

        // Recursively checks for children
        return isMinHeap(root->m_left, heap) and isMinHeap(root->m_right, heap);
    }

    bool isMaxHeap(Node* root, PQueue& heap){
        // Checks if at leaf or empty and returns true as done
        if (root == nullptr) {
            return true;
        }

        // Checks if left child doesen't follow properties and returns false if so
        if (root->m_left != nullptr and heap.m_priorFunc(root->m_patient) < heap.m_priorFunc(root->m_left->m_patient)){
            return false;
        }

        // Checks if right child doesen't follow properties and returns false if so
        if (root->m_right != nullptr and heap.m_priorFunc(root->m_patient) < heap.m_priorFunc(root->m_right->m_patient)){
            return false;
        }

        // Recursively checks for children
        return isMaxHeap(root->m_left, heap) and isMaxHeap(root->m_right, heap);
    }

    vector<int> trackRemoveal(PQueue& heap, int numRemoved){
        // Creates vector to store priority score of
        // the nodes removed
        vector<int> removedElements;

        for (int i = 0; i<numRemoved; i++){
            removedElements.push_back(heap.m_priorFunc(heap.getNextPatient()));
        }

        // Returns the completed list
        return removedElements;
    }

    bool checkNPLRecursive(Node* node){
        // Checks if at leaf/empty
        if (node == nullptr){
            // Returns true as this is acceptable
            return true;
        }

        // Determines length of left and right children
        int leftNPL = (node->m_left != nullptr) ? node->m_left->m_npl : -1;
        int rightNPL = (node->m_right != nullptr) ? node->m_right->m_npl : -1;

        // Calculates expected NPL
        int expectedNPL = 1 + min(leftNPL, rightNPL);

        // Check if the node's NPL matches expected NPL
        if (node->m_npl != expectedNPL){
            // Returns false if it doesen't
            return false;
        }

        // Recursively checks left and right subtrees
        return checkNPLRecursive(node->m_left) and checkNPLRecursive(node->m_right);
    }

//************************TESTING FUNCTIONS************************
    // Function: insertPatient (max heap)
    // Case: 300 nodes inserted to max skew tree
    // Expected result: tree retains max priority
    bool testInsertMaxHeap(){
        // Creates the heap
        PQueue queue(priorityFn1, MAXHEAP, SKEW);

        // Inserts the Nodes
        insertRanNodes(queue, 300);

        // returns result of test for if maxHeap
        return isMaxHeap(queue.m_heap, queue);
    }

    // Function: insertPatient (min heap)
    // Case: 300 nodes inserted to min skew tree
    // Expected result: tree retains min priority
    bool testInsertMinHeap(){
        // Creates the heap
        PQueue queue(priorityFn2, MINHEAP, SKEW);

        // Inserts the Nodes
        insertRanNodes(queue, 300);

        // returns result of test for if maxHeap
        return isMinHeap(queue.m_heap, queue);
    }

    // Function: getNextPatient (max heap)
    // Case: 300 nodes deleted from max skew tree,
    //       where priority of each is tracked in vector
    // Expected result: Vector is in descending order
    bool testGetNextPatientMax(){
        // Creates the heap
        PQueue queue(priorityFn1, MAXHEAP, SKEW);

        // Inserts the Nodes
        insertRanNodes(queue, 600);

        // Removes the nodes and gets vector keeping track
        vector<int> removedList = trackRemoveal(queue, 300);

        // Checks if descending and returns true or false
        // depending on result
        if (is_sorted(removedList.begin(), removedList.end(), greater<int>())){return true;}
        else {return false;}
    }

    // Function: getNextPatient (min heap)
    // Case: 300 nodes deleted from min skew tree,
    //       where priority of each is tracked in vector
    // Expected result: Vector is in descending order
    bool testGetNextPatientMin(){
        // Creates the heap
        PQueue queue(priorityFn2, MINHEAP, SKEW);

        // Inserts the Nodes
        insertRanNodes(queue, 600);

        // Removes the nodes and gets vector keeping track
        vector<int> removedList = trackRemoveal(queue, 300);

        // Checks if descending and returns true or false
        // depending on result
        if (is_sorted(removedList.begin(), removedList.end())){return true;}
        else {return false;}
    }

    // Function: insertPatient (leftist heap)
    // Case: Checks if tree has correct NPL values after
    //       300 inserts
    // Expected result: Tree has correct npl values all the way through
    bool testInsertLeftist(){
        // Creates the heap
        PQueue queue(priorityFn2, MINHEAP, LEFTIST);

        // Inserts the Nodes
        insertRanNodes(queue, 300);

        // Returns result of the NPL check
        return checkNPLRecursive(queue.m_heap);
    }

    // Function: insertPatient (leftist heap)
    // Case: Checks if leftist tree retaing heap property for min and max
    //       after 300 inserts
    // Expected result: Tree has correct npl values all the way through
    bool testKeepHeapPropertLeftist(){
        // Creates the min heap and checks if valid
        PQueue queue1(priorityFn2, MINHEAP, LEFTIST);
        insertRanNodes(queue1, 300);
        bool minSucess = isMinHeap(queue1.m_heap, queue1);

        // Creates the max heap and checks if valid
        PQueue queue2(priorityFn1, MAXHEAP, LEFTIST);
        insertRanNodes(queue2, 300);
        bool maxSucess = isMaxHeap(queue2.m_heap, queue2);

        // Checks if both structures retain heap property and
        // returns the result
        if (maxSucess and minSucess){return true;}
        else {return false;}
    }

    // Function: setPriority
    // Case: Checks if any data is lost after changing priority
    // Expected result: Nothing is lost and size before is same after
    bool testSuccessfulSetPriority(){
        // Creates the heap
        PQueue queue(priorityFn2, MINHEAP, LEFTIST);

        // Inserts the Nodes
        insertRanNodes(queue, 300);

        // Changes the priority
        queue.setPriorityFn(priorityFn1, MAXHEAP);

        // Checks if size is still 300, returns true if it is
        // and false if not
        if (queue.m_size == 300){return true;}
        else{return false;}
    }

    // Function: mergeWithQueue
    // Case: Merging null queue with filled queue
    // Expected result: Sucessful merge so left hand size is now that of rhs
    bool testMergeFilledIntoNull(){
        // Creates and fills heap
        PQueue queue1(priorityFn2, MINHEAP, LEFTIST);
        insertRanNodes(queue1, 300);

        // Creates empty heap
        PQueue queue2(priorityFn2, MINHEAP, LEFTIST);

        // Merges the two
        queue2 = queue1;

        // Checks if merge was successful if left has same size as right
        // and false if not
        if (queue1.m_size == queue2.m_size){return true;}
        else{return false;}
    }

    // Function: Pqueue (copy constructor)
    // Case: Copying an existing heap when creating another
    // Expected result: Successful copy so same size
    bool testCopyConstructorNormalCase(){
        // Creates and fills heap
        PQueue queue1(priorityFn2, MINHEAP, LEFTIST);
        insertRanNodes(queue1, 300);

        // Creates heap with copy constructor
        PQueue queue2(queue1);

        // Checks if copy was successful if left has same size as right
        // and false if not
        if (queue1.m_size == queue2.m_size){return true;}
        else{return false;}
    }

    // Function: Pqueue (copy constructor)
    // Case: Trying to copy an empty constructor
    // Expected result: Does nothing so same size
    bool testCopyConstructorEdgeCase(){
        // Creates and fills heap
        PQueue queue1(priorityFn2, MINHEAP, LEFTIST);

        // Creates heap with copy constructor
        PQueue queue2(queue1);

        // Checks if copy was did nothing returns true if so
        // and false if not
        if (queue1.m_size == queue2.m_size){return true;}
        else{return false;}
    }

    // Function: operator= (overloaded assignment)
    // Case: Copying an existing heap when creating another
    // Expected result: Successful copy so same size
    bool testOverloadedAssignmentOperatorNormalCase(){
        // Creates and fills heap
        PQueue queue1(priorityFn2, MINHEAP, LEFTIST);
        insertRanNodes(queue1, 300);

        // Creates copy with overloaded assgnment
        PQueue queue2(priorityFn2, MINHEAP, LEFTIST);
        queue2 = queue1;

        // Checks if copy was successful if left has same size as right
        // and false if not
        if (queue1.m_size == queue2.m_size){return true;}
        else{return false;}
    }

    // Function: operator= (overloaded assignment)
    // Case: Trying to copy an empty heap
    // Expected result: Sucesfully copied so same size
    bool testOverloadedAssignmentOperatorNormalEdge(){
        // Creates and fills heap
        PQueue queue1(priorityFn2, MINHEAP, LEFTIST);

        // Creates heap with copy constructor
        PQueue queue2(priorityFn2, MINHEAP, LEFTIST);
        queue2 = queue1;

        // Checks if copy was did nothing returns true if so
        // and false if not
        if (queue1.m_size == queue2.m_size){return true;}
        else{return false;}
    }

    // Function: getNext
    // Case: Trying to remove node from empty heap
    // Expected result: Throws an error
    bool testGetNextPatientErrorCase(){
        // Creates and fills heap
        PQueue queue1(priorityFn2, MINHEAP, LEFTIST);

        // Tries function and return true if it catches error
        try{queue1.getNextPatient();}
        catch (std::out_of_range&){return true;}

        // Otherwise returns false
        return false;
    }

    // Function: mergeWithQueue
    // Case: Trying to copy heaps of different types
    // Expected result: Throws an error
    bool testMergeWithQueueErrorCase(){
        // Creates and fills heaps
        PQueue queue1(priorityFn2, MINHEAP, LEFTIST);
        PQueue queue2(priorityFn2, MAXHEAP, SKEW);

        // Tries function and return true if it catches error
        try{queue1.mergeWithQueue(queue2);}
        catch (std::domain_error&){return true;}

        // Otherwise returns false
        return false;
    }

};

int main(){
    // Creates tester object
    Tester tester;

    if (tester.testInsertMaxHeap()){
        cout << "insert testing for max heap passed" << endl;}
    else{
        cout << "insert testing for max heap failed" << endl;}

    if (tester.testInsertMinHeap()){
        cout << "insert testing for min heap passed" << endl;}
    else{
        cout << "insert testing for min heap failed" << endl;}

    if (tester.testGetNextPatientMax()){
        cout << "remove testing for max heap passed" << endl;}
    else{
        cout << "remove testing for max heap failed" << endl;}

    if (tester.testGetNextPatientMin()){
        cout << "remove testing for min heap passed" << endl;}
    else{
        cout << "remove testing for min heap failed" << endl;}

    if (tester.testInsertLeftist()){
        cout << "NPL testing for leftist heap passed" << endl;}
    else{
        cout << "NPL testing for leftist heap failed" << endl;}

    if (tester.testKeepHeapPropertLeftist()){
        cout << "Keep heap testing for leftist passed" << endl;}
    else{
        cout << "Keep heap testing for leftist failed" << endl;}
    
    if (tester.testSuccessfulSetPriority()){
        cout << "Set priority testing passed" << endl;}
    else{
        cout << "Set Priority testing failed" << endl;}

    if (tester.testMergeFilledIntoNull()){
        cout << "Merge filled into null testing passed" << endl;}
    else{
        cout << "Merge filled into null testing failed" << endl;}

    if (tester.testCopyConstructorNormalCase()){
        cout << "Copy constructor normal case test passed" << endl;}
    else{
        cout << "Copy constructor normal case test failed" << endl;}
    
    if (tester.testCopyConstructorEdgeCase()){
        cout << "Copy constructor edge case test passed" << endl;}
    else{
        cout << "Copy constructor edge case test failed" << endl;}

    if (tester.testOverloadedAssignmentOperatorNormalCase()){
        cout << "Overloaded equal operator normal case test passed" << endl;}
    else{
        cout << "Overloaded equal operator normal case test failed" << endl;}
    
    if (tester.testOverloadedAssignmentOperatorNormalEdge()){
        cout << "Overloaded equal operator edge case test passed" << endl;}
    else{
        cout << "Overloaded equal operator edge case test failed" << endl;}

    if (tester.testGetNextPatientErrorCase()){
        cout << "Get next patient error case test passed" << endl;}
    else{
        cout << "Get next patient error case test failed" << endl;}
    
    if (tester.testMergeWithQueueErrorCase()){
        cout << "Merge with Queue error case test passed" << endl;}
    else{
        cout << "Merge with Queue error case test failed" << endl;}
}



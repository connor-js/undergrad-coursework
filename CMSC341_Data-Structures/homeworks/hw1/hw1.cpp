/*
Title: hw1
Author: Connor Silbiger
Date: 8/10/23
Description: Answers for each of the questions in homework 1
*/

#include<iostream>
#include<string>
using namespace std;

void questionOne(){
    // Defines needed variables
    double * dp[10];

    // Runs for every value in ptr list
    for (int i=0;i<10;i++) {
        // Allocates memory and sets equal to 0.0
        dp[i] = new double;
        *dp[i] = 0.0; 
    }
}

void questionTwo(int **dataStructure){
    // Defines Variables.
    int init = 10;
    int rows = 10;
    int columns = 10;

    // Allocates data for the data structure.
    dataStructure = new int*[rows];

    // Runs for every single row.
    for (int i=0; i < rows; i++){
        // Allocates memory for list
        dataStructure[i] = new int[columns];

        // Runs for every single column.
        for (int j = 0; j < columns; j++){ 
            // Puts data in list then increments it by 10.
            dataStructure[i][j] = init;
            init = init+10;
        } 
    }
}

void LinkedList::append(const string& toInsert){
    // Node is allocated and filled,
    Node* newNode = new Node();
    newNode->m_elem = toInsert;
    
    // Checks if LL is empty
    if (m_head == nullptr){
        // Sets new node to m_head and stops
        m_head = newNode;
        return;
    }

    // Otherwise runs if LL is filled
    // Defines temporary node sets to m_head
    Node* temp = m_head;

    // Runs until at end of LL
    while (temp->m_next != nullptr){
        temp = temp->m_next;
    }
    // Sets m_next of last node to created node succussfully
    // adding it in
    temp->m_next = newNode;
}

void LinkedList::removeTail(){
    // Checks if LL is empty
    if (m_head == nullptr){
        // Throws error as can't remove from empty list
        throw runtime_error("Cannot remove from an empty list");
    }

    // Checks if there is only one node in LL
    if (m_head->m_next == nullptr){
        // Deletes m_head and sets rest to nullptr
        delete m_head;
        m_head = nullptr;
        return;
    }

    // Runs regularly if there is linked list filled with more
    // than one element
    // Defines and initiallises needed variables
    Node* prev = nullptr;
    Node* curr = m_head;

    // Loops unitl at the end of the linked list
    while (curr->m_next != nullptr){
        prev = curr;
        curr = curr->m_next;
    }

    // Sets previous node m_next to nullptr and deletes last node
    prev->m_next = nullptr;
    delete curr;
}

bool questionEight(){
    // Defines needed variables and objects.
    bool testResult = true;
    LinkedList emptyLL;
    LinkedList singleNodeLL;
    LinkedList doubleNodeLL;

    // Fills objects.
    singleNodeLL.append("someElement");
    doubleNodeLL.append("someFirstElement");
    doubleNodeLL.append("someSecondElement");

    // Case: An edge case where you are trying to remove a node from an empty linked list
    // Expected result: Catches a runtime error that pops up
    try{
        emptyLL.removeTail();
        testResult = false;
        cout << "Remove tail function edge case failed" << endl;
        }
    catch(runtime_error& error){
        cout << "Remove tail function edge case passed" << endl;
        }

    // Case: An normal case when you are removing a node from a linked list with only one node
    // Expected result: Removes succusfully
    try{
        singleNodeLL.removeTail();
        if (singleNodeLL.empty()){
            cout << "Remove tail normal case with one node LL passed" << endl;
        }
        else{
            testResult = false;
            cout << "Remove tail normal case with one node LL failed" << endl;
        }
    }
    catch(runtime_error& error){
        testResult = false;
        cout << "Remove tail normal case with one node LL failed" << endl;
        }

    // Case: An normal case when your trying to remove a node from a linked list that has 
    // more than one node
    try{
        doubleNodeLL.removeTail();
        doubleNodeLL.removeTail();
        if (doubleNodeLL.empty()){
            cout << "Remove tail normal case with multiple node LL passed" << endl;
        }
        else{
            testResult = false;
            cout << "Remove tail normal case with multiple node LL failed" << endl;
        }
    }
    catch(runtime_error& error){
        testResult = false;
        cout << "Remove tail normal case with multiple node LL failed" << endl;
    }
    return testResult;
}

int main() {
    Creates needed variables
    int **newTest = nullptr;
    int **array = nullptr;

    // Calls functions
    questionOne();
    questionTwo(newTest);
    questionThree();
    questionFour();
    questionEight();

    // Ends the program.
    return 0;
}
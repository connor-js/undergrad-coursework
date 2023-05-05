/***********************************************************
 ** File:    LL.cpp
 ** Project: CMSC 202 - Project 5
 ** Author:  Connor Silbiger
 ** Date     4/28/2023
 ** Section: N/A
 ** This file contains the header and definitions for LL class
 **********************************************************/

#include <string>
#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

//DO NOT ADD ANY CONSTANTS OR FUNCTIONS TO ANY CLASS

// Templated Node class
// Normal node except that each node can hold a pair <T,int>
// where the first value is templated and the second value is the frequency
// (or quantity) of the first
// For example, if T was a string then it would hold string,int
template <class T>
class Node {
public:
  Node( const T& data ); //Node Constructor - Assume each quan
  pair<T,int>& GetData(); //Node Data Getter
  void SetData( const pair<T,int>& ); //Node Data Setter
  Node<T>* GetNext(); //Node m_next getter
  void SetNext( Node<T>* next ); //Node m_next setter
private:
  pair <T,int> m_data; //Holds templated data
  Node<T>* m_next; //Pointer to next node
};

template <class T>
Node<T>::Node( const T& data ) {
  m_data = make_pair(data,1);
  m_next = nullptr;
}

template <class T>
pair<T,int>& Node<T>::GetData() {
   return m_data;
}

template <class T>
void Node<T>::SetData( const pair<T,int>& data ) {
   m_data = data;
}

template <class T>
Node<T>* Node<T>::GetNext() {
   return m_next;
}

template <class T>
void Node<T>::SetNext( Node<T>* next ) {
   m_next = next;
}

//Templated Linked List class
template <class T>
class LL {
 public:
  // Name: LL() (Linked List) - Default Constructor
  // Desc: Used to build a new linked list
  // Preconditions: None
  // Postconditions: Creates a new linked list where m_head points to nullptr
  LL();
  // Name: ~LL() - Destructor
  // Desc: Used to destruct a LL
  // Preconditions: There is an existing LL with at least one node
  // Postconditions: A LL is deallocated (including dynamically allocated nodes)
  //                 to have no memory leaks!
 ~LL();
  // Name: LL (Copy Constructor)
  // Desc: Creates a copy of existing LL
  //       Requires a LL - REQUIRED to be implemented even if not used
  // Preconditions: Source LL exists
  // Postconditions: Copy of source LL
  LL(const LL&);
  // Name: operator= (Overloaded Assignment Operator)
  // Desc: Makes two LL of the same type have identical number of nodes and values
  // Preconditions: Requires two linked lists of the same templated type
  //                REQUIRED to be implemented even if not used
  // Postconditions: Two idenetical LL
  LL<T>& operator= (const LL&);
  // Name: Find
  // Desc: Iterates through LL and returns node if data found
  // Preconditions: LL Populated
  // Postconditions: Returns nullptr if not found OR Node pointer if found
  Node<T>* Find(const T& data);
  // Name: Insert
  // Desc: Either inserts a node to the linked list OR increments frequency of first
  //       Takes in data. If "first" (of pair) NOT in list, adds node
  //       If "first" (of pair) is already in list, increments quantity
  //       Inserts "first" in order with no duplicates
  // Preconditions: Requires a LL.
  // Postconditions: Node inserted in LL based on first value (or quantity incremented)
  void Insert(const T&);
  // Name: RemoveAt
  // Desc: Removes a node at a particular position based on data passed (matches first)
  // Preconditions: LL with at least one node. 
  // Postconditions: Removes first node with passed value (in first)
  void RemoveAt(const T&);
  // Name: Display
  // Desc: Display all nodes in linked list
  // Preconditions: Outputs the LL
  // Postconditions: Displays the pair in each node of LL 
  void Display();
  // Name: GetSize
  // Desc: Returns the size of the LL
  // Preconditions: Requires a LL
  // Postconditions: Returns m_size
  int GetSize();
  // Name: operator<< (Overloaded << operator)
  // Desc: Returns the ostream of the data in each node
  // Preconditions: Requires a LL
  // Postconditions: Returns an ostream with the data from each node on different line
  template <class U>
  friend ostream& operator<<(ostream& output, const LL<U>&);
  // Name: Overloaded [] operator
  // Desc: When passed an integer, returns the data at that location
  // Precondition: Existing LL
  // Postcondition: Returns pair from LL using []
  pair<T,int>& operator[] (int x);//Overloaded [] operator to pull data from LL
private:
  Node <T> *m_head; //Node pointer for the head
  int m_size; //Number of nodes in queue
};
//*****************************************************************
//Implement LL here

template <class T>
LL<T>::LL() {
  m_head = nullptr;
  m_size = 0;
}

template <class T>
LL<T>::~LL() {
  // Needed variables are defined
  Node<T> *currentNode = m_head; // Current node being accessed.

  // Iterates through the linked list.
  while (currentNode != nullptr){
    // Head is set to the current node.
    // Current Node points to the next node.
    m_head = currentNode;
    currentNode = currentNode->GetNext();

    // Head node memory is then removed and m_size set to 0.
    delete m_head;
  }
}

template <class T>
LL<T>::LL(const LL& listToCopy){
  // Needed variables are defined for deleting current linked list.
  m_head = nullptr;
  Node<T> *currentNode = m_head; // The current node.

  // Iterates through the linked list
  while (currentNode != nullptr){
    // Head is set to the current node
    // Current Node points to the next node
    currentNode = currentNode->GetNext();

    // Head node memory is then removed
    delete m_head;
  }

  // Size of linked list is set to 0 an
  m_size = 0;

  // Necessary variables are defined for copying
  bool isHead = true; // Check for head of linked list.
  Node<T> *currentCopyNode = listToCopy.m_head; // copy node being acessed.
  Node<T> *currentActlNode = m_head; // Real linked list being acessed.
  
  // Runs until reaching last value of linked list being copied.
  while (currentCopyNode != nullptr){
    // Runs if at head of linked list.
    if (isHead == true){
      // Creates new node and data is added.
      Node<T> *newNode = new Node<T>(currentCopyNode->GetData().first);
      newNode->GetData().second = currentCopyNode->GetData().second;

      // Sets node as the header and changes bool to false.
      m_head = newNode;
      isHead = false;

      // Next node is moved to and size and size of the linked
      // list is incremented.
      currentCopyNode = currentCopyNode->GetNext();
      currentActlNode = m_head;
      m_size += 1;
    }

    else{
      // Creates new Node with data and sets it to next.
      Node<T> *newNode = new Node<T>(currentCopyNode->GetData().first);
      newNode->GetData().second = currentCopyNode->GetData().second;
      currentActlNode->SetNext(newNode);

      // Next node is incremented to.
      currentCopyNode = currentCopyNode->GetNext();
      currentActlNode = currentActlNode->GetNext();
      m_size += 1;
    }
  } 
}

template <class T>
LL<T>& LL<T>::operator= (const LL& listToCopy){
  // Needed variables are defined for deleting currentnlinked list.
  Node<T> *currentNode = m_head; // The current node.

  // Iterates through the linked list
  while (currentNode != nullptr){
    // Head is set to the current node
    // Current Node points to the next node
    m_head = currentNode;
    currentNode = currentNode->GetNext();

    // Head node memory is then removed
    delete m_head;
  }

  // Size of linked list is set to 0 an
  m_size = 0;

  // Necessary variables are defined for copying
  bool isHead = true; // Check for head of linked list.
  Node<T> *currentCopyNode = listToCopy.m_head; // copy node being acessed.
  Node<T> *currentActlNode = m_head; // Real linked list being acessed.
  
  // Runs until reaching last value of linked list being copied.
  while (currentCopyNode != nullptr){
    // Runs if at head of linked list.
    if (isHead == true){
      // Creates new node and data is added.
      Node<T> *newNode = new Node<T>(currentCopyNode->GetData().first);
      newNode->GetData().second = currentCopyNode->GetData().second;

      // Sets node as the header and changes bool to false.
      m_head = newNode;
      isHead = false;

      // Next node is moved to and size and size of the linked
      // list is incremented.
      currentCopyNode = currentCopyNode->GetNext();
      currentActlNode = m_head;
      m_size += 1;
    }

    else{
      // Creates new Node with data and sets it to next.
      Node<T> *newNode = new Node<T>(currentCopyNode->GetData().first);
      newNode->GetData().second = currentCopyNode->GetData().second;
      currentActlNode->SetNext(newNode);

      // Next node is incremented to.
      currentCopyNode = currentCopyNode->GetNext();
      currentActlNode = currentActlNode->GetNext();
      m_size += 1;
    }
  }
  return *this;
}

template <class T>
Node<T>* LL<T>::Find(const T& data){
  // Needed variables are defined.
  Node<T> *currentNode = m_head; // Current node being acessed.

  // Iterates through the linked list.
  while (currentNode != nullptr){
    // Runs if data and the nodes data matches.
    if (currentNode->GetData().first == data){
      // Returns the node being looked for.
      return currentNode;
    }

    // Current Node points to the next node.
    currentNode = currentNode->GetNext();
  }

  // Return nullptr if node does not exist.
  return nullptr;
}

template <class T>
void LL<T>::Insert(const T& newInput){
  // Needed variables are defined.
  Node<T> *currentNode = m_head; // Current node being acessed.
  bool alreadyExists = false; // Check for if data already exists.
  Node<T> *previousNode; // Node previous to the current.

  // Iterates through the linked list.
  while (currentNode != nullptr){
    // Runs if both nodes first data matches.
    if (currentNode->GetData().first == newInput){
      // Increments the datas frequency
      currentNode->GetData().second += 1;

      // Flags that data already exists and size incremented.
      alreadyExists = true;
    }
    // Increments current node.
    currentNode = currentNode->GetNext();
  }

  // Runs if data does not already exist.
  if (alreadyExists == false){
    // Goes back to the start of linked list and node created.
    currentNode = m_head;
    Node<T> *newNode = new Node(newInput);

    // Runs if new data is the first entry.
    if(currentNode == nullptr){
      // New node is placed as start of list and size incremented.
      m_head = newNode;
      m_size += 1;

      // Function stopped from continuing
      return;
    }

    // Iterates through the linked list.
    while (currentNode != nullptr){  
      // Runs if new node is smaller than current node.
      if (currentNode->GetData().first > newInput){
        // Runs if head is larger than new data.
        if (currentNode == m_head){
          // New node made head and points to previous head.
          newNode->SetNext(currentNode);
          m_head = newNode;

          // Size incremented and code stopped.
          m_size += 1;
          return;
        }

        // Runs if not involving head of linked list.
        else{
          // Previous node made to point at new and new to
          // point at current.
          previousNode->SetNext(newNode);
          newNode->SetNext(currentNode);

          // Size incremented and code stopped.
          m_size += 1;
          return;
        }
      }

      // Runs if new data is the largest entry and no data has been
      // added
      if(currentNode->GetNext() == nullptr){
        // New node is placed at end of list and size incremented.
        currentNode->SetNext(newNode);
        m_size += 1;

        // Stops code from continuing to run.
        return;
      }
      // Increments current node and previous node.
      previousNode = currentNode;
      currentNode = currentNode->GetNext();
    }
  }
}

template <class T>
void LL<T>::RemoveAt(const T& data){
  // Needed variables are defined
  Node<T> *currentNode = m_head; // Current node being accessed.
  Node<T> *previousNode; // Node previous to the current.

  // Iterates through the linked list.

  while (currentNode != nullptr){
    // Runs if data deleted matches a node.
    if (&currentNode->GetData().first == &data){
      // Runs if removing m_head.
      if (currentNode == m_head){
        // Next node made head and current node deleted.
        m_head = currentNode->GetNext();
        delete currentNode;

        // Current node made head and size subtracted.
        currentNode = m_head;
        m_size -= 1;
      }
      // Runs if not involving head of linked list.
      else{
        // Previous node made to point at next and current 
        // is deleted.
        previousNode->SetNext(currentNode->GetNext());
        delete currentNode;

        // Previous node made current and size subtracted.
        currentNode = previousNode;
        m_size -= 1;
      }
    }

    // Current Node points to the next node.
    previousNode = currentNode;
    currentNode = currentNode->GetNext();
  }
} 

template <class T>
void LL<T>::Display(){
  // Needed variables are defined
  Node<T> *currentNode = m_head; // Current node being accessed.

  // Iterates through the linked list
  while (currentNode != nullptr){
    // Outputs node type and quantity.
    cout << currentNode->GetData().first << ":";
    cout << currentNode->GetData().second << endl;

    // Current Node points to the next node
    currentNode = currentNode->GetNext();
  }
  // Outputs that end of linked list has been reached.
  cout << "END" << endl;
}

template <class T>
int LL<T>::GetSize(){
  return m_size;
}

template <class U>
ostream& operator<<(ostream& output, const LL<U>& linkedList){
  // Needed variables are defined
  Node<U> *currentNode = linkedList.m_head; // Current node being accessed.

  // Iterates through the linked list
  while (currentNode != nullptr){
    // Outputs node type and quantity.
    output << currentNode->GetData().first << ":";
    output << currentNode->GetData().second << endl;

    // Current Node points to the next node
    currentNode = currentNode->GetNext();
  }
  // Returns the finished output.
  return output;
}

template <class T>
pair<T,int>& LL<T>::operator[] (int x){
  // Needed variables are defined
  Node<T> *currentNode = m_head; // Current node being accessed.
  int currentLocation = 0; // Location of current node.


  // Iterates through the linked list
  while (currentNode != nullptr){
    // Runs if at the spot of entered number.
    if (currentLocation == x){
      // Returns the pair of data.
      return currentNode->GetData();
    }

    // Current Node points to the next node.
    currentNode = currentNode->GetNext();
    currentLocation += 1;
  }
  // Returns last pair of data if no data is 
  // found (proxy as value will always be found.)
  return currentNode->GetData();
}
// CMSC 341 - Fall 2023 - Project 3
#include "pqueue.h"
//********************************PQUEUE FUNCTIONS********************************
// Name: PQueue (overloaded constructor)
// Desc: Constructor creates empty heap with base identity based off input
// Preconditions: Valid priority, heap type and structure input
// Postconditions: Empty heap created with priority, heap type and structur defined
PQueue::PQueue(prifn_t priFn, HEAPTYPE heapType, STRUCTURE structure){
  // Assigns charterstics of queue passed through
  m_priorFunc = priFn;
  m_heapType = heapType;  
  m_structure = structure;

  // Sets the others to default
  m_heap = nullptr;
  m_size = 0;
}

// Name: ~PQueue (destructor)
// Desc: Deallocates all memory used
// Preconditions: That the heap exists
// Postconditions: Heap deallocated and variables set to nullptr
PQueue::~PQueue(){
  // Deletes the tree
  deleteHeap(m_heap);

  // Deallocates all variables
  m_priorFunc = 0;
  m_size = 0;
  m_heap = nullptr;
}

// Name: clear
// Desc: Deallocates all memory used
// Preconditions: That the heap exists
// Postconditions: Heap deallocated and variables set to nullptr
void PQueue::clear(){
  // Deletes the tree
  deleteHeap(m_heap);

  // Deallocates all variables
  m_priorFunc = 0;
  m_heap = nullptr;
  m_size = 0;
}

// Name: PQueue (copy constructor)
// Desc: Copy contructor that creates a deep copy of heap
//       and private variables
// Preconditions: Heap exists and is passed through
// Postconditions: Creats deep copy of heap and copies
//                 private variables like size, priority etc...
PQueue::PQueue(const PQueue& rhs){
  // Creats a copy and assigns root
  m_heap = nullptr;
  m_heap = copyHeap(m_heap);

  // Assigns charterstics of queue passed through
  m_priorFunc = rhs.m_priorFunc;
  m_heapType = rhs.m_heapType;  
  m_structure = rhs.m_structure;

  // Sets the size to that passed through
  m_size = rhs.m_size;
}

// Name: operator= (overloaded equals operator)
// Desc: Copy contructor that creates a deep copy of heap
//       and private variables
// Preconditions: Heap exists and is passed through
// Postconditions: Creats deep copy of heap and copies
//                 private variables like size, priority etc...
PQueue& PQueue::operator=(const PQueue& rhs){
  // Creats a copy and assigns root
  m_heap = copyHeap(m_heap);

  // Assigns charterstics of queue passed through
  m_priorFunc = rhs.m_priorFunc;
  m_heapType = rhs.m_heapType;  
  m_structure = rhs.m_structure;

  // Sets the size to that passed through
  m_size = rhs.m_size;
  
  // Returns competely copied
  return *this;
}

// Name: mergeWithQueue
// Desc: Function that merges two queues together
// Preconditions: Heaps exist and are not empty
// Postconditions: Creats deep copy of aheap and copies
//                 private variables like size, priority etc...
//                 unless mismatch
void PQueue::mergeWithQueue(PQueue& rhs){
  // Makes no changes if user tries self assignment
  if (this == &rhs){return;}

  // Checks if priority and data structure don't match
  if (m_priorFunc != rhs.m_priorFunc or m_structure != rhs.m_structure){
    // Throws an error if so
    throw std::domain_error("Cannot merge heaps with different priorities or data structures");
  }

  // Checks if structure is skew adnd priority is fn1
  if (m_structure == SKEW and m_heapType == MAXHEAP){
    // Merges heaps together and properly adjusts size of heap
    m_heap = mergeMaxSkew(m_heap, rhs.m_heap);
    m_size = m_size + rhs.m_size;
  }

  // Checks if structure is skew adnd priority is fn2
  else if (m_structure == SKEW and m_heapType == MINHEAP){
    // Merges heaps together and properly adjusts size of heap
    m_heap = mergeMinSkew(m_heap, rhs.m_heap);
    m_size = m_size + rhs.m_size;
  }

  // Checks if structure is leftist adnd priority is fn1
  else if (m_structure == LEFTIST and m_heapType == MAXHEAP){
    // Merges heaps together and properly adjusts size of heap
    m_heap = mergeMaxLeftist(m_heap, rhs.m_heap);
    m_size = m_size + rhs.m_size;
  }

  // Checks if structure is leftist adnd priority is fn2
  else if  (m_structure == LEFTIST and m_heapType == MINHEAP){
    // Merges heaps together and properly adjusts size of heap
    m_heap = mergeMinLeftist(m_heap, rhs.m_heap);
    m_size = m_size + rhs.m_size;
  }
}


// Name: Insert Patient
// Desc: Inserts a singular patient into any hrap
// Preconditions: Heaps exist and patient is passed
// Postconditions: Creats deep copy of aheap and copies
//                 private variables like size, priority etc...
//                 unless mismatch
void PQueue::insertPatient(const Patient& patient){
  // Creates the new node and puts into queue with same characteristics
  Node* newPatient = new Node(patient);
  PQueue newQueue = PQueue(m_priorFunc, m_heapType, m_structure);
  newQueue.m_heap = newPatient;

  // Merges patient to the existing heap
  mergeWithQueue(newQueue);
}

int PQueue::numPatients() const{
  // Returns the number of patients that is stored
  return m_size;
}

prifn_t PQueue::getPriorityFn() const{
  // Returns the priority function
  return m_priorFunc;
}

Patient PQueue::getNextPatient(){
  // Checks is queue empty
  if (m_heap == nullptr){
    // Throws out of ran error
    throw std::out_of_range("Cannot delete node from an empty heap");
  }

  // Continue to delete if not null
  // Store the left and right children
  Node* leftChild = m_heap->m_left;
  Node* rightChild = m_heap->m_right;

  // Delete the root and sets new to left child
  delete m_heap;
  m_heap = leftChild;

  // Turns right child into queue so it can be merged
  PQueue newQueue = PQueue(m_priorFunc, m_heapType, m_structure);
  newQueue.m_heap = rightChild;

  // Merge the left and right child then return new root
  mergeWithQueue(newQueue);
  return m_heap->m_patient;

}

void PQueue::setPriorityFn(prifn_t priFn, HEAPTYPE heapType){
  // Creates new heap with wanted characteristics
  PQueue newHeap = PQueue(priFn, m_heapType, m_structure);

  // Creates new heap with changed priority and gets the head
  changeHeapCharacteristic(m_heap, newHeap);
  Node* newRoot = newHeap.m_heap;

  // Clears current memory then replace root with new root
  deleteHeap(m_heap);
  m_heap = newRoot;
  
}

void PQueue::setStructure(STRUCTURE structure){
  // Creates new heap with wanted characteristics
  PQueue newHeap = PQueue(m_priorFunc, m_heapType, structure);

  // Creates new heap with changed priority and gets the head
  changeHeapCharacteristic(m_heap, newHeap);
  Node* newRoot = newHeap.m_heap;

  // Clears current object memory then replace root with new root
  deleteHeap(m_heap);
  m_heap = newRoot;
}

STRUCTURE PQueue::getStructure() const{
  // Returns the structure
  return m_structure;
}

HEAPTYPE PQueue::getHeapType() const{
  // Returns the heap type
  return m_heapType;
}

void PQueue::printPatientQueue() const{
  // Outputs the queue
  preorderTraversalOutput(m_heap);
}

void PQueue::dump() const{
  if (m_size == 0) {
    cout << "Empty heap.\n" ;
  } else {
    dump(m_heap);
  }
  cout << endl;
}
void PQueue::dump(Node *pos) const{
  if ( pos != nullptr ) {
    cout << "(";
    dump(pos->m_left);
    if (m_structure == SKEW)
        cout << m_priorFunc(pos->m_patient) << ":" << pos->m_patient.getPatient();
    else
        cout << m_priorFunc(pos->m_patient) << ":" << pos->m_patient.getPatient() << ":" << pos->m_npl;
    dump(pos->m_right);
    cout << ")";
  }
}

ostream& operator<<(ostream& sout, const Patient& patient){
  sout  << patient.getPatient() 
        << ", temperature: " << patient.getTemperature()
        << ", oxygen: " << patient.getOxygen()
        << ", respiratory: " << patient.getRR()
        << ", blood pressure: " << patient.getBP()
        << ", nurse opinion: " << patient.getOpinion();
  return sout;
}
ostream& operator<<(ostream& sout, const Node& node){
  sout << node.getPatient();
  return sout;
}

//********************************HELPER FUNCTIONS********************************
// Name: swapNodes
// Desc: Function that swaps two nodes via their memory address
// Preconditions: Two nodes exist (works with null ptrs)
// Postconditions: The nodes are successfully swapped 
void PQueue::swapNodes(Node*& nodeOne, Node*& nodeTwo){
  // Works simply swaps what each node points to using a temporary node
  Node* tempNode = nodeOne;
  nodeOne = nodeTwo;
  nodeTwo = tempNode;
}

void PQueue::swapChildren(Node*& parent){
  // Works simply swaps what each node points to using a temporary node
  Node* tempNode = parent->m_left;
  parent->m_left = parent->m_right;
  parent->m_right = tempNode;
}

// Name: deleteHeap
// Desc: Function that deallocates a heap
// Preconditions: Heap exists and is passed through
// Postconditions: Heap sucesfully deallocated
void PQueue::deleteHeap(Node* root){
  // Checks if at leaf and returns if so
  if (root == nullptr){return;}

  // Recursively deletes left and right subtrees
  deleteHeap(root->m_left);
  deleteHeap(root->m_right);

  // Actually peforms the deleting
  delete root;
}

// Name: createCopy
// Desc: Function that creates a deep copy of heap
// Preconditions: Heap exists and is passed through
// Postconditions: Returns deep copy of aheap
Node* PQueue::copyHeap(Node* root){
  // Checks if nullptr and returns it if so
  if (root == nullptr){return nullptr;}

  // Create the new node with patient
  Node* newNode = new Node(root->m_patient);

  //Copies over the data and then runs recursively to add children
  newNode->m_npl = root->m_npl;
  newNode->m_left = copyHeap(root->m_left);
  newNode->m_right = copyHeap(root->m_right);

  // Returns node
  return newNode;
}

// Name: mergeMinSkew
// Desc: Function that merges two min skew heaps
// Preconditions: heap exists and is passed through
// Postconditions: Sucesfully merges the two heap together
Node* PQueue::mergeMinSkew(Node *currentNode, Node *nodeToBeAdded){
  // Checks if either of nodes is empty, if so returns as at end of tree
  // or because no changes have to be made
  if (currentNode == nullptr){return nodeToBeAdded;}
  if (nodeToBeAdded == nullptr){return currentNode;}

  // Checks if the root/parent isn't the smaller node
  if (m_priorFunc(currentNode->getPatient()) > m_priorFunc(nodeToBeAdded->getPatient())){
    // Swaps them if so
    swapNodes(currentNode, nodeToBeAdded);
  }

  // Recursively calls to merge right subtree if need be
  currentNode->m_right = mergeMinSkew(currentNode->m_right, nodeToBeAdded);

  // Finishes by swapping children to follow skew properties
  swapNodes(currentNode->m_left, currentNode->m_right);
  return currentNode;
}

// Name: mergeMaxSkew
// Desc: Function that merges two max skew heaps
// Preconditions: heap exists and is passed through
// Postconditions: Sucesfully merges the two heap together
Node* PQueue::mergeMaxSkew(Node *currentNode, Node *nodeToBeAdded){
  // Checks if either of nodes is empty, if so returns as at end of tree
  // or because no changes have to be made
  if (currentNode == nullptr){return nodeToBeAdded;}
  if (nodeToBeAdded == nullptr){return currentNode;}

  // Checks if the root/parent is the smaller node
  if (m_priorFunc(currentNode->getPatient()) < m_priorFunc(nodeToBeAdded->getPatient())){
    // Swaps them if so
    swapNodes(currentNode, nodeToBeAdded);
  }

  // Recursively calls to merge right subtree if need be
  currentNode->m_right = mergeMaxSkew(currentNode->m_right, nodeToBeAdded);

  // Finishes by swapping children to follow skew properties
  swapNodes(currentNode->m_left, currentNode->m_right);
  return currentNode;
}

// Name: mergeMinLeftist
// Desc: Function that merges two min leftist heaps
// Preconditions: heap exists and is passed through
// Postconditions: Sucesfully merges the two heap together
Node* PQueue::mergeMinLeftist(Node *currentNode, Node *nodeToBeAdded){
  // Checks if either of nodes is empty, if so returns as at end of tree
  // or because no changes have to be made
  if (currentNode == nullptr){return nodeToBeAdded;}
  if (nodeToBeAdded == nullptr){return currentNode;}

  // Checks if the root/parent is the greater node
  if (m_priorFunc(currentNode->getPatient()) > m_priorFunc(nodeToBeAdded->getPatient())){
    // Swaps them if so
    swapNodes(currentNode, nodeToBeAdded);
  }

  // Recursively calls to merge right subtree if need be
  currentNode->m_right = mergeMinLeftist(currentNode->m_right, nodeToBeAdded);

  // Checks if following leftist properties
  if(!currentNode->m_left or getRank(currentNode->m_left) < getRank(currentNode->m_right)){
    // Swaps children if not following lefttist properties
    swapChildren(currentNode);
  }

  // Updates the rank of node
  currentNode->m_npl = getRank(currentNode->m_right) + 1;
  return currentNode;
}

// Name: mergeMaxLeftist
// Desc: Function that merges two max leftist heaps
// Preconditions: heap exists and is passed through
// Postconditions: Sucesfully merges the two heap together
Node* PQueue::mergeMaxLeftist(Node *currentNode, Node *nodeToBeAdded){
  // Checks if either of nodes is empty, if so returns as at end of tree
  // or because no changes have to be made
  if (currentNode == nullptr){return nodeToBeAdded;}
  if (nodeToBeAdded == nullptr){return currentNode;}

  // Checks if the root/parent isn't the greater node
  if (m_priorFunc(currentNode->getPatient()) < m_priorFunc(nodeToBeAdded->getPatient())){
    // Swaps them if so
    swapNodes(currentNode, nodeToBeAdded);
  }

  // Recursively calls to merge right subtree if need be
  currentNode->m_right = mergeMaxLeftist(currentNode->m_right, nodeToBeAdded);

  // Checks if following leftist properties
  if(!currentNode->m_left or getRank(currentNode->m_left) < getRank(currentNode->m_right)){
    // Swaps children if not following lefttist properties
    swapChildren(currentNode);
  }

  // Updates the rank of node
  currentNode->m_npl = getRank(currentNode->m_right) + 1;
  return currentNode;
}

// Name: changeHeapCharacterstic
// Desc: Function that changes the characteristic of a heap
//       based on the type passed though
// Preconditions: heap exists and is passed through
// Postconditions: Sucesfully switches characteristic of heap
void PQueue::changeHeapCharacteristic(Node* root, PQueue& newQueue){
  // Checks if nullptr and returns it if so
  if (root == nullptr){return;}

  // Inserts patient to new queue with wanted charcterstics
  // then continues
  newQueue.insertPatient(root->m_patient);

  // Recursively traverse the left subtree
  changeHeapCharacteristic(root->m_left, newQueue);

  // Recursively traverse the right subtree
  changeHeapCharacteristic(root->m_right, newQueue);
}

// Name: preorderTraversalOutput
// Desc: Function that outputs a heap
// Preconditions: heap exists and root passed through
// Postconditions: Sucesfully outputs the entire heap
void PQueue::preorderTraversalOutput(Node* root) const{
  // Base case were if current node is null returns
  if (root == nullptr) {return;}

  // Outpute the node
  cout << root << endl;

  // Recursively traverse the left subtree
  preorderTraversalOutput(root->m_left);

  // Recursively traverse the right subtree
  preorderTraversalOutput(root->m_right);
}

int PQueue::getRank(Node* node){
  // If the node is null returns 0 as the rank
  if (node == nullptr){return 0;}

  // Otherwise returns rank as is
  return node->m_npl;
}
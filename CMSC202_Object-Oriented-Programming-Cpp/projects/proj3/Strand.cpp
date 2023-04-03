//Title: Sequencer.h
//Author: Connor Silbiger
//Date: 3/25/2023
//Description: This is part of the Transcription and Translation Project in CMSC 202 @ UMBC

#include "Strand.h"

Strand::Strand() {
  // Initializes the linked list to default values
  m_head = nullptr;
  m_tail = nullptr;
  m_size = 0;
  m_name = "default";
}

Strand::Strand(string strandName) {
  // Initializes the linked list to default values with name
  m_head = nullptr;
  m_tail = nullptr;
  m_size = 0;
  m_name = strandName;
}

Strand::~Strand() {
  // Needed variables are defined
  Node *currentNode = m_head;

  // Iterates through the linked list
  while (currentNode != nullptr){
    // Head is set to the current node
    // Current Node points to the next node
    m_head = currentNode;
    currentNode = currentNode->m_next;

    // Head node memory is then removed
    delete m_head;
  }
}

void Strand::InsertEnd(char data){
  // New node is created is defined
  Node *newNucleotoid = new Node;

  // Data for new node is assigned
  newNucleotoid->m_data = data;
  newNucleotoid->m_next = nullptr;

  // Runs if linked list is empty
  if (m_head == nullptr){
    // Assigns head and tail to new value
    m_head = newNucleotoid;
    m_tail = newNucleotoid;
  }

  // Runs if lined list is not empty
  else{
  // Size is incremented and m_tail is updated
  m_size += 1;
  m_tail->m_next = newNucleotoid;
  m_tail = newNucleotoid;
  }
}

string Strand::GetName(){
  return m_name;
}

int Strand::GetSize(){
  return m_size;
}

void Strand::ReverseSequence(){
  // Necessary variables are defined
  Node *currentNode = m_head;
  Node *previousNode = nullptr;
  Node *nextNode = nullptr;

  // Linked list is iterated through
  while (currentNode != nullptr){
    // Next node actually made next node in linked list
    nextNode = currentNode->m_next;

    // Current node then changed to point backwards
    currentNode->m_next = previousNode;

    // Nodes setup for next use
    previousNode = currentNode;
    currentNode = nextNode; 
  }
  // Head and tail are assigned to correct locations
  m_tail = m_head;
  m_head = previousNode;
}

char Strand::GetData(int nodeNum){
  // Necessary variables are defined
  Node *currentNode = m_head;

  // List iterated through
  for (int i = 0; i < nodeNum; i++){
    currentNode = currentNode->m_next;
  }

  // Returns the final 
  return currentNode->m_data;
}

ostream &operator<< (ostream &output, Strand &myStrand){
  // For loop used to iterate through linked list
  for (int i = 0; i < myStrand.m_size + 1; i++){
    // Data of individual part of strand output
    output << myStrand.GetData(i) << "->";
  }
  // Output line is ended
  output << "END" << endl;
  return output;
}
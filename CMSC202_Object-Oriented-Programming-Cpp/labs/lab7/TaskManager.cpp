#include "TaskManager.h"

// Constructor
// Initializes the linked list to default values
TaskManager::TaskManager() {
  m_head = nullptr;
  m_size = 0;
}

// COMPLETE THIS FUNCTION
// Destructor
// Deallocates and removes the tasks from the task manager
TaskManager::~TaskManager() {

}

// COMPLETE THIS FUNCTION
// InsertTask
// Inserts a new task at the end of the list
void TaskManager::InsertTask(string taskName) {

}

// COMPLETE THIS FUNCTION
// RemoveOldestTask
// Removes the task at the beginning of the list
void TaskManager::RemoveOldestTask() {
    
}

// DisplayTasks
// Iterate through the list and display the names of the tasks from oldest to newest
void TaskManager::DisplayTasks() {
  Task* curr = m_head;
  cout << "OLDEST" << endl;
  while (curr != nullptr) {
    cout << curr->m_taskName << endl;
    curr = curr->m_next;
  }
  cout << "NEWEST\nSIZE:" << m_size << endl;
  cout << endl;
}

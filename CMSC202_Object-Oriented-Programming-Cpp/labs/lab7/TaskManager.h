#ifndef TASKMANAGER_H
#define TASKMANAGER_H

#include <iostream>
#include <string>
using namespace std;

// The nodes of the linked list, storing the name of the task
// and the address of the next task in the linked list
struct Task {
    string m_taskName; // task name
    Task* m_next; // address of next task
    Task(string taskName) { // overloaded constructor
        m_taskName = taskName;
        m_next = nullptr;
    }
};

// The linked list, which stores tasks as the nodes, and can
// perform operations such as adding, removing, and displaying tasks
class TaskManager {
    public:
        TaskManager(); // default constructor, initializes member variables to default values
        ~TaskManager(); // destructor, deallocates all tasks in the linked list
        void InsertTask(string taskName); // inserts a task at the end of the linked list
        void RemoveOldestTask(); // removes the task at the beginning of the linked list
        void DisplayTasks(); // displays all tasks in order from oldest to newest
    private:
        Task* m_head; // pointer to the beginning of the linked list
        int m_size; // size of the linked list
};

#endif
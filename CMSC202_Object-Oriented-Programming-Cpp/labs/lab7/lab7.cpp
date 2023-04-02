//Name: Lab 7
//Date: 3/16/2023
//Description: Practicing linked lists

#include "TaskManager.h"
using namespace std;

int main(){
  TaskManager* taskManager = new TaskManager(); //Dynamically allocates a new linked list
  taskManager->DisplayTasks(); //Displays current list (which should be empty)
  taskManager->InsertTask("Wash Dishes"); //Inserts a new task
  taskManager->DisplayTasks(); //Displays current list (which should have one task)
  taskManager->RemoveOldestTask(); //Removes the task at the end
  taskManager->DisplayTasks(); //Displays current list (which should be empty)
  taskManager->InsertTask("Clean Room"); //Inserts a new task
  taskManager->InsertTask("Finish Homework"); //Inserts a new task
  taskManager->InsertTask("Walk Dog"); //Inserts a new task
  taskManager->DisplayTasks(); //Displays current list (which should have three tasks)
  taskManager->RemoveOldestTask(); //Removes the task at the end
  taskManager->DisplayTasks(); //Displays current list (which should have two tasks)
  delete taskManager; //Calls destructor
}

/*****************************************************************************
 ** File: lab11b.cpp
 ** Lab: CMSC 202 Lab 11b - Templates
 ** Author:  CMSC 202
 **
*****************************************************************************/
#include <iostream>
#include <string>
using namespace std;

/*
Implement the UserArray class that creates a dynamically allocated array
of the given size and performs the functions described in the lab document.
*/
/******Implement UserArray Class here******************/
template <class T>
class UserArray
{
public:
  UserArray(int size){
    m_array = new T [size];
    m_size = size;
  }

  ~UserArray(){
    if (m_size != 0){
      delete[] m_array;
    }
  }

  void SetArray(T* newArray){
    for (int i = 0; i < m_size; i++){
      m_array[i] = newArray[i];
    }
  }

  void AddToEach(T data){
    for (int i = 0; i < m_size; i++){
      m_array[i] = m_array[i] + data;
    }
  }

  T GetItem(int index){
    return m_array[index];
  }

  void DisplayAll(){
    for (int i = 0; i < m_size; i++){
      cout << m_array[i] << endl;
    }
  }



private:
  T* m_array;
  int m_size;

};




//int main provided
int main() {
  //Integer array for Exam grades
  UserArray<int> ExamGrades(10);
  int myGrades[10] = { 76,100,90,75,83,95,92,87,91,100 };
  ExamGrades.SetArray(myGrades);
  cout << "Exam Grades Array:" << endl;
  ExamGrades.DisplayAll();
  cout << endl;
  
  //Add five to each Exam grade
  cout << "Exam Grades Array After Adding 5 to Each:" << endl;
  ExamGrades.AddToEach(5);
  ExamGrades.DisplayAll();
  cout << endl;
  
  //String array for courses
  UserArray<string> springCourses(4);
  string courseList[4] = { "CMSC202", "CMSC203", "PHIL100", "MATH152" };
  springCourses.SetArray(courseList);
  cout << "Spring Course List:" << endl;
  springCourses.DisplayAll();
  cout << endl;
  
  //Add -SPRING2021 to each course
  cout << "Fall Courses After Adding -SPRING2023 to Each:" << endl;
  springCourses.AddToEach("-SPRING2023");
  springCourses.DisplayAll();
  return 0;
}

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

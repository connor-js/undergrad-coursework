"""

File: attendance.py
Author: Connor Silbiger
Date: 9/16/22
Section: 56
Description:
    This is a program that converts hours to minutes so that teachers
    can find exactly how many minutes a student spends attending class.

"""
# Program name is displayed to the user.
print("Attendance checker")

# User is asked to give the inputs needed for calculations and students name.
student_name = input("Please enter the student's name: ")
student_num_hour = float(input("How many hours was the student in class? "))

# Calculations are made to find exact num. minutes.
student_num_minutes = student_num_hour * 60

# Student and the total amount of minutes spent in class is displayed to user.
print(
    "{} was in class for a total of {} minutes.".
    format(student_name, student_num_minutes)
)

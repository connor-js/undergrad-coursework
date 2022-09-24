"""

File: attendance.py
Author: Connor Silbiger
Date: 9/16/22
Section: 56
Description:
    The program takes a users float input and uses it to calculate a grade
    for a given student

"""
# Program name is displayed to the user.
print("Welcome to the grade calculator!")

# User is asked to give the inputs needed to calculate a grade.
student_grade = float(input("Please enter the grade (as a float): "))

# Grade is calculated from input.
if student_grade >= 0 and student_grade < 60:
    print("The grade would be: F")
elif student_grade >= 60 and student_grade < 63:
    print("The grade would be: D-")
elif student_grade >= 63 and student_grade < 66:
    print("The grade would be: D")
elif student_grade >= 66 and student_grade < 70:
    print("The grade would be: D+")
elif student_grade >= 70 and student_grade < 73:
    print("The grade would be: C-")
elif student_grade >= 73 and student_grade < 76:
    print("The grade would be: C")
elif student_grade >= 76 and student_grade < 80:
    print("The grade would be: C+")
elif student_grade >= 80 and student_grade < 83:
    print("The grade would be: B-")
elif student_grade >= 83 and student_grade < 86:
    print("The grade would be: B")
elif student_grade >= 86 and student_grade < 90:
    print("The grade would be: B+")
elif student_grade >= 90 and student_grade < 93:
    print("The grade would be: A-")
elif student_grade >= 93 and student_grade < 96:
    print("The grade would be: A")
elif student_grade >= 96 and student_grade <= 100:
    print("The grade would be: A+")
else:
    print("That is not a valid input for a grade!")

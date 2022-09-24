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
print("Welcome to the salary calculator!")

# User is asked to give the input needed to calculate paycheck.
input_text = "Please the numbers of hours you worked (as a float): "
hours_worked = float(input(input_text))

# Input is used to determine salary.
if hours_worked >= 0 and hours_worked <= 40:
    paycheck = hours_worked * 12.5
    print("Your paycheck will be: ${}".format(paycheck))

elif hours_worked > 40:
    paycheck = hours_worked * 18.75
    paycheck += 500
    print("Your paycheck will be: ${}".format(paycheck))

else:
    print("That is not a valid input")

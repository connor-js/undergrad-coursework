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
print("Welcome to the future month calculator")

# User is asked to give the inputs needed to calculate month of year.
ask_text = "How may months in the future should we go? (enter as an int) "
start_month = int(input("What month are we starting in? (enter as an int) "))
months_in_future = int(input(ask_text))


# Input is summed, checked and divided (if need be) to corresponding month.
final_month = start_month + months_in_future
if final_month > 12:
    final_month %= 12

# Final month integer will used to assign corresponding month.
if final_month == 1:
    print("the month will be January")
elif final_month == 2:
    print("the month will be February")
elif final_month == 3:
    print("the month will be March")
elif final_month == 4:
    print("the month will be April")
elif final_month == 5:
    print("the month will be May")
elif final_month == 6:
    print("the month will be June")
elif final_month == 7:
    print("the month will be July")
elif final_month == 8:
    print("the month will be August")
elif final_month == 9:
    print("the month will be September")
elif final_month == 10:
    print("the month will be October")
elif final_month == 11:
    print("the month will be November")
else:
    print("the month will be December")

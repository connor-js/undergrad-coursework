"""

File: attendance.py
Author: Connor Silbiger
Date: 9/16/22
Section: 56
Description:
    The program takes a users integer inputs and then finds the frequency
    of a selected integer.

"""
# Nessacery variables are defined
value_list = list()
frequency = 0

# User is asked to give the inputs that are going to be checked for frequency.
for i in range(6):
    value_list.append(int(input(f"Please enter value #{i+1} into data \
list: ")))

# User inputs the value thats freqency will be checked
number_check = int(input("Please enter a number to check the frequency: "))

# Value is checked for frequency.
for i in value_list:
    if number_check == i:
        frequency += 1

# Frequency is displayed to the user.
print(f"We found {frequency} value(s) of {number_check} within the data list \
given")

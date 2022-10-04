"""

File: attendance.py
Author: Connor Silbiger
Date: 9/16/22
Section: 56
Description:
    The program takes a users integer inputs and then determines is they are
    negative or positive. Finally dislaying this to user.

"""
# Nessacery variables are defined
value_list = list()
value_number = 0
num_of_values = int(input("How many items do you wish to enter into the list? "))

# User gives the inputs that are going to be checked if positve or negative.
for i in range(num_of_values):
    value_list_text = f"Please enter value #{i + 1} into data list: "
    value_list.append(int(input(value_list_text)))

# Value is determined positve or negative or neither then displayed.
for i in value_list:
    value_number += 1

    if i > 0:
        print(f"Value #{value_number} [{i}] is positve")

    elif i < 0:
        print(f"Value #{value_number} [{i}] is negative")

    else:
        print(f"Value #{value_number} [{i}] is unsigned")

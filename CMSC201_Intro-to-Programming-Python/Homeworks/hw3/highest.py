"""

File: attendance.py
Author: Connor Silbiger
Date: 9/16/22
Section: 56
Description:
    The program takes a users integer inputs and then determines
    which integer is the highest.

"""
# Nessacery variables are defined.
value_list = list()
value_number = 0
num_values_text = "How many items do you wish to enter into the list? "
num_of_values = int(input(num_values_text))

# User gives the inputs that are going to be checked to find highest number.
for i in range(num_of_values):
    value_list_text = f"Please enter value #{i + 1} into data list: "
    value_list.append(int(input(value_list_text)))

# Values are compared to find highest number.
highest_number = value_list[0]

for i in value_list:
    if i > highest_number:
        highest_number = i

# Highest number is displayed to the user.
print(f"The highest value is {highest_number}")

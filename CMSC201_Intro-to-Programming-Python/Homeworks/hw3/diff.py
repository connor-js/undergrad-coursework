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
comparison = 0
largest_difference = 0
num_of_values = int(input("How many items do you wish to enter into the list? "))

# User gives the inputs that are going to be checked to find highest number.
for i in range(num_of_values):
    value_list_text = f"Please enter value #{i + 1} into data list: "
    value_list.append(int(input(value_list_text)))

# Values are compared to find which is higher and lower.
list_range = len(value_list) - 1

for i in range(list_range):
    if value_list[comparison] > value_list[comparison + 1]:
        difference = value_list[comparison] - value_list[comparison + 1]
        if difference > largest_difference:
            largest_difference = difference

    else:
        difference = value_list[comparison + 1] - value_list[comparison]
        if difference > largest_difference:
            largest_difference = difference

    comparison += 1

# The largest difference is displayed to the user.
print(f"The highest difference between values is {largest_difference}")

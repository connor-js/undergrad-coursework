"""

File: attendance.py
Author: Connor Silbiger
Date: 9/16/22
Section: 56
Description:
    The program takes a users hexadecimal string input
    and calculates it in base 10.

"""

# Constants are defined.
VALID_CHARACHTERS = "123456789ABCDEF"

if __name__ == '__main__':

    # Introduction is printed to the user.
    print("Welcome to the hexadecimal value calculator!")

    # Input is taken and necessary values defined.
    user_input = input("Please enter a value: ")
    power_amount = len(user_input) - 1
    total = 0

    # Calculations for total are made and out come displayed to user.
    for value in user_input:
        multiple = VALID_CHARACHTERS.split(value)
        multiple = len(multiple[0]) + 1
        power_calculation = 16 ** power_amount
        total_add = multiple * power_calculation
        power_amount -= 1
        total += total_add

    print(f"The decimal value of that is {total}")

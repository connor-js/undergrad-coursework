"""

File: attendance.py
Author: Connor Silbiger
Date: 9/16/22
Section: 56
Description:
    The program takes a users string input and verifys
    if is valid hex value.

"""

# Constants are defined.
VALID_CHARACHTERS = ["1", "2", "3", "4", "5", "6", "7", "8", "9",
                    "A", "B", "C", "D", "E", "F"]

if __name__ == '__main__':

    # Introduction is printed to the user.
    print("Welcome to the hexadecimal value checker!")

    # Input is taken and necessary values defined.
    input_index = 0
    user_input = input("Please enter a value: ")

    # Value is compared determing if valid or not, then outcome displayed.
    for value in user_input:
        if value not in VALID_CHARACHTERS:
            print(f"Index [{input_index}]: {value} : is an INVALID hex value")

        else:
            print(f"Index [{input_index}]: {value} : is a valid hex value")

        input_index += 1

"""
File: hailstone.py
Author: Connor Silbiger
Date: 29/11/22
Section: 56
Description: This file contains python code that implements the "flight"
  of a hailstone, following the HOTPO rules (also known as the Collatz
  Conjecture), recursively
"""

# NO CONSTANTS NEEDED, THE NUMBERS USED IN flight() ARE
#    PART OF A FORMULA/MATHEMATICAL CONJECTURE

def flight(height, count = 0):
    """
    recursively calculates the path of a hailstone
    :param height: the height of the hailstone
    :return: a recursive call, which at the end returns the number
        of "steps"taken for the hailstone to reach a height of 1
    """

    #### BASE CASES:
    # if height is zero or lower, print out an "invalid" message and return 0
    # stops when it reachs height of 1 (the ground)
    if height <= 0:
        print("That is an invalid height")
        return count

    if height == 1:
        print(f"height of {int(height)}")
        return count

    #### RECURSIVE CASES:
    # if the current height is even, divide it by 2
    else:

        if height % 2 == 0:
            print(f"height of {int(height)}")
            return flight(height / 2, count + 1)
    # if the current height is odd, multiply it by 3, then add 1
        if height % 2 != 0:
            print(f"height of {int(height)}")
            return flight((height * 3) + 1, count + 1)


if __name__ == "__main__":

    print("Welcome to the Hailstone Simulator!")
    msg = "Please enter a height for the hailstone to start at: "
    start_height = int(input(msg))

    # recursive call goes here
    steps = flight(start_height)

    print("\nIt took", steps, "steps to hit the ground.")
    print("Thank you for using the Hailstone Simulator!\n")


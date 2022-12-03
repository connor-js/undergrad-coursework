"""
File: piecewise1.py
Author: Connor Silbiger
Date: 12/1/22
Section: 56
Description:
    This is a program that that caluclates and displays the outcomes for
    a piecewise function based off an input for 'x' from the user.
"""


def piecewise_function(x_value):
    """
    Mathematical function is calculated were if x<2 then f(x)=3
    and if x>2 then f(x) = 4*f(x-1).
    :param x_value: Value of x for the function.
    :return: 3 and multiplied recursive function.
    """
    # Base call that goes into effect if x is below 2.
    if x_value < 2:
        # Three is returned.
        return 3

    # Recursive call where x is decrease by 1.
    # Computation where function is multiplied by 4.
    return 4 * piecewise_function(x_value - 1)


if __name__ == '__main__':
    # Input taken then used by function to calculate and display outcome.
    initial_x_value = int(input("Enter the x value for piecewise function: "))
    print(piecewise_function(initial_x_value))

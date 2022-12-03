"""
File: negative.py
Author: Connor Silbiger
Date: 12/1/22
Section: 56
Description:
    This is a program that find the first negative
    number within a list.
"""


def findNegativeValue(number_list, list_length):
    """
    Function that finds the first negative value in a list
    and returns it.
    :param: number_list: List of number being checked for negative.
    :param: list_length: The number of items within the list.
    :return: number_list[0]: The first negative number.
    """
    # Base call that goes into effect if x is below 0.
    if number_list[0] < 0:
        # Returns negative number.
        return number_list[0]

    # Recursive call where first item in list is removed
    # Computation that just repeats until negative number is found.
    return findNegativeValue(number_list[1: list_length], list_length - 1)

if __name__ == "__main__":
    # Finds negative value somewhere in the middle of list
    exampleLst = [1, 2, -3, -4, 5]
    print(findNegativeValue(exampleLst, len(exampleLst)))
    # outputs -3

    # Finds negative value in the beginning of list.
    exampleLst = [-1, 2, 3, 4, 5]
    print(findNegativeValue(exampleLst, len(exampleLst)))

    # Finds negative value at the end of list.
    exampleLst = [1, 2, 3, 4, -5]
    print(findNegativeValue(exampleLst, len(exampleLst)))

"""
File: piecewise1.py
Author: Connor Silbiger
Date: 12/1/22
Section: 56
Description:
    This is a program that takes an input for a string then has a specific
    collection of charachters, also input, replace by another in input
    string.
"""


def slice_replace(big_string, find_string, replace_with):
    """
    Function that takes a string and replaces all
    specified charachters with a string.
    :param big_string: string being checked if containing other string.
    :param find_string: string looked for and replaced in "big_string".
    :param replace_with: string that will replace "find_string" in big_string".
    :return: big_string: The fully replaced string.
    """
    # Base call that goes into effect if value being found is not in string.
    if find_string not in big_string:
        # String is returned
        return big_string

    # Helper function finds & extracts "find_stirng" variable if need be.
    string = string_replace(big_string, find_string, replace_with)

    # Recursive call where length of "find_string" is removed from string.
    # Computation where helper functions returned value is added to function.
    if string == replace_with:
        return string + slice_replace(big_string[len(find_string): 
                                len(big_string)], find_string, replace_with)

    # Recursive call where length of first character is removed from string.
    # Computation where helper functions returned value is added to function.
    return string + slice_replace(big_string[1: len(big_string)],
                                    find_string, replace_with)


def string_replace(string_input, find_string, replace_with):
    """
    Function that take specific number of charachters from a string
    & replaces them if they are equal to another specified string.
    :param string_input: string being checked if containing other string.
    :param find_string: string looked for and replaced in "big_string".
    :param replace_with: string that will replace "find_string" in big_string".
    :return: big_string: The fully replaced string.
    """
    # Only runs if length of string input is greater than whats being checked
    if len(find_string) <= len(string_input):
        # Reduced string to length of string looking to replace
        # and checks for string that needs to be replaced.
        string_input = list(string_input)
        string_input = string_input[0: len(find_string)]
        string_input = "".join(string_input)

        # Replaces String if it exists
        if find_string == string_input:
            string_input = replace_with
            return string_input

    # Returns first value as if there is no replacement it is placed
    # to account for what is removed in slice replace function
    return string_input[0]


if __name__ == '__main__':
    # Input for needed variable are taken.
    input_string = input("Enter the string to use: ")
    string_to_find = input("Enter the string to find: ")
    string_to_replace = input("Enter the string to replace: ")

    # Function called with input variables.
    print(slice_replace(input_string, string_to_find, string_to_replace))

""""
File: lab06.py
Author: Connor Silbiger
Date: 9/16/22
Section: 56
Description:
    The program takes lists and prints out 
    the number of letters.

"""

def sum_list(numbers):
    """
    Sums a list of integers
    :param numbers: a list of integers
    :return: the sum of the integers in numbers
    """
    sum = 0
    for number in numbers:
        sum += number
    return sum


def get_string_lengths(strings):
    """
    Given a list of strings, return a list of integers representing
    the lengths of the input strings
    :param strings: a list of strings
    :return: a list of integers representing the lengths of the input strings
    """
    sum_list = list()
    for words in strings:
        num_of_letters = len(words)
        sum_list.append(num_of_letters)
    return sum_list


def get_names():
    """
    Asks the user for a list of names
    :return: a list of strings for the names the user entered
    """
    strings = list()
    go = True
    while go == True:
        string = input("Enter a name, STOP to stop: ")
        if string == "STOP":
            go = False
        else:
            strings.append(string)
    return strings





if __name__ == '__main__':
    kitties = [
        "Jules",
        "Stubby",
        "Tybalt",
        "Scooter",
        "KC",
        "Garfield",
        "Bucky"
    ]

    # print the sum of the lengths of the strings in kitties
    numbers = get_string_lengths(kitties)
    kitties_sum = sum_list(numbers)
    print(f"There are {kitties_sum} letters in kitties.")
    
    
    puppers = [
        "Charlie",
        "Chuck",
        "Chuckadero",
        "Char",
        "Charmander",
        "Charles, Lord of Hearts, King of Snuggles"
    ]

    # prints the sum of the lengths of the strings in puppers
    numbers = get_string_lengths(puppers)
    puppers_sum = sum_list(numbers)
    print(f"There are {puppers_sum} letters in puppers.")

    # gets names from the user and reports how many letters are in all the names.
    strings = get_names()
    numbers = get_string_lengths(strings)
    strings_sum = sum_list(numbers)
    print(f"There are {strings_sum} letters in list of entered strings.")

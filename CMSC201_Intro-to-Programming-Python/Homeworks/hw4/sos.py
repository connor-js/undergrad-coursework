"""

File: attendance.py
Author: Connor Silbiger
Date: 9/16/22
Section: 56
Description:
    The program takes a users integer input and uses this to calculate
    the sum of squares of number.

"""
if __name__ == '__main__':

    # Introduction is printed to the user.
    intro_text_1 = "Welcome to the sum of squares calculator!\n"
    intro_text_2 = "To exit enter -1 as your integer input.\n"
    print(intro_text_1 + intro_text_2)

    # Needed variables are defined/input for the loop that runs program.
    integer_input = None

    while integer_input != -1:
        integer_input = int(input("Please enter an integer (larger than 1): "))

        # Input is validated and sum_of_squares total reset for new input.
        if integer_input > 1 :
            sum_of_squares = 0

            # Calculations are made to find sum of squares.
            for i in range(integer_input + 1):
                squared_number = i**2
                sum_of_squares += squared_number

            # Sum of squares displayed to the user.
            print("The sum of squares is {sum_of_squares}\n")

        # Input that has failed validation is ignored and error message sent.
        else:
            print("That is not an aceeptable number.\n")

    # Goodbye message is displayed to to the user.
    print("Thank you for using the calculator, goodbye!")

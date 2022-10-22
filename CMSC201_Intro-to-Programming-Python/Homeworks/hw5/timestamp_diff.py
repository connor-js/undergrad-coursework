"""

File: attendance.py
Author: Connor Silbiger
Date: 9/16/22
Section: 56
Description:
    The program takes a users string input for two times
    of the day and finds the difference in times.

"""

if __name__ == '__main__':

    # Introduction is printed to the user.
    print("Welcome to the time stamp decipher'er!")
    print("Enter two values to find the time difference.")

    # Necessary values are defined.
    start_comparison = False
    final_total = 0
    num_of_loops = 0

    # Loop runs to calculate difference in minutes.
    for i in range(2):
        accept_input = False
        multiple = 3600

        # Input is taken and then split into list via ":".
        while accept_input is False:
            includes_letter = False
            two_numbers = True
            timestamp = input(f"Please enter timestamp #{i+1}: ")
            number_list = timestamp.split(":")
            list_length = len(number_list)

            # Input checked to make sure values next ":" are of two numbers.
            for x in range(3):
                if len(number_list[x]) != 2:
                    two_numbers = False

            # List values converted to integer for calculations and validation.
            for z in range(list_length):
                try:
                    number_list[z] = int(number_list[z])

                except ValueError:
                    includes_letter = True

            # Code is validated and loop reset if not valid
            error_text = "That is not an acceptable input."

            if includes_letter == True:
                print(error_text)

            elif two_numbers == False:
                print(error_text)

            elif len(number_list) != 3:
                print(error_text)

            elif number_list[0] > 23:
                print(error_text)

            elif number_list[1] > 59:
                print(error_text)

            elif number_list[2] > 59:
                print(error_text)

            else:
                accept_input = True

        # Loop runs to add/subtract minutes from total to find difference.
        for number in number_list:
            second_amount = number * multiple
            multiple /= 60

            # Adds if loop has ran less than three times (full cycle of list).
            if num_of_loops < 3:
                final_total += second_amount
                num_of_loops += 1

            # Subtracts if loop has run three times (full cycle of list).
            else:
                final_total -= second_amount

    # Difference checked to see if it's negative, if so then made positive.
    if final_total < 0:
        final_total *= -1

    # Seconds are used to calculate difference in hours, minutes and seconds.
    hour = int(final_total // 3600)
    minute = int((final_total % 3600) // 60)
    second = int((final_total % 3600) % 60)

    # Results are displayed to the user.
    print(f"That's {hour} hour(s), {minute} minutes(s) and {second} seconds.")
    print(f"However, in seconds that is: {int(final_total)}")

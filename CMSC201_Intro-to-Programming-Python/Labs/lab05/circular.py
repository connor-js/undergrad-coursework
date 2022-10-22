"""

File: attendance.py
Author: Connor Silbiger
Date: 9/16/22
Section: 56
Description:
    The program takes a users input and uses circular rotation to
    find any repeats.

"""

if __name__ == '__main__':

    # Neccesary variable are created.
    user_input = input("Enter a string: ")
    rotation_count = 0
    no_rotation = 0

    # Input is made lower case and white space is removed.
    user_input = user_input.strip()
    user_input = "".join(user_input.split())
    user_input = user_input.lower()

    # Loop runs through all possible rotations.
    for k in range(len(user_input)-1):
        rotate_1 = user_input[0: k+1]
        rotate_2 = user_input[k+1:]
        full_rotate = rotate_2 + rotate_1
        rotation_count += 1

        # Rotations checked to be repeat, and printed if so.
        if full_rotate == user_input:
            print(f"{user_input} is a rotation with offset {rotation_count}")

        # Failed repeat counted.
        else:
            no_rotation += 1

    # Checks if there was any rotations, if not displays there is none to user.
    if no_rotation == rotation_count:
        print("There are no rotations of the string.")

"""

File: attendance.py
Author: Connor Silbiger
Date: 9/16/22
Section: 56
Description:
    The program takes a users input and uses it to
    calculate the prime factors.

"""

if __name__ == '__main__':

    # Introduction is printed to the user.
    print("Welcome to the prime factor calculator!")
    print("Remember that you cannot enter any integers lower than 2\n")

    # Nessacery variables are defined
    prime_numbers = [2, 3, 5, 7, 11, 13, 17, 19, 23, 29,
                    31, 37, 41, 43, 47, 53, 59, 61]
    list_of_primes = list()

    # Input for number, were prime factors will be calculated, is validated.
    selected_number = 0
    starting_number = 0
    while selected_number < 2:
        selected_number = int(input("Please enter the value: "))
        if selected_number < 2:
            print("That is not a usable value")
    starting_number = selected_number

    # Prime Factors are calculated.
    if selected_number not in prime_numbers:
        while selected_number not in prime_numbers:
            for i in prime_numbers:
                if selected_number != i:
                    number_check_1 = selected_number / i
                    number_check_2 = selected_number // i

                    if number_check_1 == number_check_2:
                        selected_number = selected_number // i
                        list_of_primes.append(i)

        list_of_primes.append(selected_number)

    else:
        list_of_primes.append(selected_number)

    # Prime factor is displayed to the user.
    print(f"\nThe prime factors of {starting_number} are:")

    for number in list_of_primes:
        print(number)

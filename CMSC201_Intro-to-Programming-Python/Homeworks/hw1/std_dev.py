"""

File: std_dev.py
Author: Connor Silbiger
Date: 9/16/22
Section: 56
Description:
    This is a program that calculates the standard deviation of
    six seperate values.

"""
# Introduction to program is displayed to the user.
print("Welcome to the standard deviation calculator!")

# User is asked to give the inputs needed for calculations.
sample_1 = float(input("Please enter the number of minutes for sample 1: "))
sample_2 = float(input("Please enter the number of minutes for sample 2: "))
sample_3 = float(input("Please enter the number of minutes for sample 3: "))
sample_4 = float(input("Please enter the number of minutes for sample 4: "))
sample_5 = float(input("Please enter the number of minutes for sample 5: "))
sample_6 = float(input("Please enter the number of minutes for sample 6: "))

# Calculations are made to mean.
add_sample_calculation = (sample_1 + sample_2 + sample_3 + sample_4 + sample_5
                        + sample_6)

mean_calculation = add_sample_calculation / 6

# Calculations are made to calculate denominator aspect of equation.
denominator_calculation_1 = sample_1 - mean_calculation
denominator_calculation_1 **= 2

denominator_calculation_2 = sample_2 - mean_calculation
denominator_calculation_2 **= 2

denominator_calculation_3 = sample_3 - mean_calculation
denominator_calculation_3 **= 2

denominator_calculation_4 = sample_4 - mean_calculation
denominator_calculation_4 **= 2

denominator_calculation_5 = sample_5 - mean_calculation
denominator_calculation_5 **= 2

denominator_calculation_6 = sample_6 - mean_calculation
denominator_calculation_6 **= 2

final_denominator_calculaition = (denominator_calculation_1
                                + denominator_calculation_2
                                + denominator_calculation_3
                                + denominator_calculation_4
                                + denominator_calculation_5
                                + denominator_calculation_6)

# Fraction calculated than square rooted as last step to calculate deviation.
fraction_calculation = final_denominator_calculaition / 5
standard_deviation = fraction_calculation ** 0.5

# Calculated standard deviation is displayed to the user.
print(
    "The standard deviation of these times was: {}"
    .format(standard_deviation)
)

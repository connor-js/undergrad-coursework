"""

File: rate_of_return.py
Author: Connor Silbiger
Date: 9/16/22
Section: 56
Description:
    This is a program that calculates the rate of returns for a persons
    selected investment.

"""
# Introduction to program is displayed to the user.
print("Welcome, let's check your rate of return on your investment.")

# User is asked to give the inputs needed for calculations and investment type.
investment_type = input("What investment opportunity did you buy? ")
price_bought = float(input("How much was the investment when you bought it? "))
price_sold = float(input("How much was the investment when you sold it? "))

# Calculations are made to find rate of return.
div_calculation = price_sold / price_bought
sqr_root_calculation = div_calculation ** 0.5
sqr_root_calculation -= 1
rate_of_return = sqr_root_calculation * 100

# Investment and the rate of return are displayed to the user.
print(
    "The {} you bought gave you a return on investment of {}%"
    .format(investment_type, rate_of_return)
)

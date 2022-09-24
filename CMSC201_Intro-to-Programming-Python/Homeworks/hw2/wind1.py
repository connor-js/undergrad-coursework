"""

File: attendance.py
Author: Connor Silbiger
Date: 9/16/22
Section: 56
Description:
    The program uses windspeed as an integer to determine what category a
    hurricane is or if windspeed qualifies as a hurricane at all.

"""
# Program name is displayed to the user.
print("Welcome to the hurricane categoriser!")

# User is asked to give the inputs needed so category can be determined.
wind_speed = int(input("What is the current windspeed (as an integer): "))

# Input is used to determine category.
if wind_speed >= 74 and wind_speed < 96:
    print("The wind's speed category is moderate.")

elif wind_speed >= 96 and wind_speed < 111:
    print("The wind's speed category is moderate.")

elif wind_speed >= 111 and wind_speed < 131:
    print("The wind's speed category is extensive.")

elif wind_speed >= 131 and wind_speed <= 155:
    print("The wind's speed category is extreme.")

elif wind_speed > 155:
    print("The wind's speed category is catastrophic.")

else:
    print("The wind speed is not high enough to be considered a hurricane.")

"""

File: attendance.py
Author: Connor Silbiger
Date: 9/16/22
Section: 56
Description:
    The program takes a users gas price inputs and calculates what station
    has the lowest prices

"""

if __name__ == '__main__':

    # Introduction is printed to the user.
    print("Welcome to the lowest gas station price finder!")

    # Needed variables are defined.
    amount_of_stations = 0
    station_price_list = list()

    # Number of stations is input and then validated.
    while amount_of_stations <= 1:
        amount_of_stations = int(input("How many prices are you comparing? "))
        if amount_of_stations < 2:
            print("There needs to be two stations for comparsion")

    # Prices are input and then validated.
    for i in range(amount_of_stations):
        station_price_text = f"Please enter station #{i + 1}'s price: $"
        station_price = float(input(station_price_text))

        while station_price <= 0:
            print(f"I wish, but ${station_price} is not a valid price")
            station_price = float(input(station_price_text))

        # Validated price is added to the price list.
        station_price_list.append(station_price)

    # Cheapest station/stations are calculated.
    station_number = 0
    cheapest_station = 0
    cheapest_price = station_price_list[0]

    for i in station_price_list:
        station_number += 1

        if i <= cheapest_price:
            cheapest_price = i
            cheapest_station = station_number

    # Cheapest prices are displayed to user.
    print(f"The cheapest is station #{cheapest_station} at ${cheapest_price}")

"""

File: attendance.py
Author: Connor Silbiger
Date: 9/16/22
Section: 56
Description:
    The program takes a users gas price inputs and calculates what station
    has the lowest prices, which has the highest and the average.

"""

if __name__ == '__main__':

    # Introduction is printed to the user.
    print("Welcome to the lowest gas price finder!")
    print("Press quit when you've entered all the stations you'd like to.\n")

    # Needed variables are defined.
    add_stations = True
    station_price_list = list()
    station_number = 1

    # Number of stations is input and then validated.
    while add_stations != False:

        # Prices are input and then validated.
        station_price_text = f"Please give station #{station_number}'s price: "
        station_price = input(station_price_text)

        # Number of stations is validated making sure to be >2.
        if station_price == "quit":
            if len(station_price_list) < 2:
                print("There needs to be at least two stations to compare")
                add_stations = True

            else:
                add_stations = False

        else:
            station_price = float(station_price)

            if station_price <= 0:
                print(f"I wish, but {station_price}$ is not a valid price")

            # Validated price is added to the price list.
            else:
                station_price_list.append(station_price)
                station_number += 1

    # Cheapest station, most expensive station and average is calculated
    station_number = 0
    cheapest_station = 0
    cheapest_price = station_price_list[0]
    pricey_station = 0
    high_price = station_price_list[0]
    total_price = 0

    for i in station_price_list:
        station_number += 1
        total_price += i

        if i <= cheapest_price:
            cheapest_price = i
            cheapest_station = station_number

        if i >= high_price:
            high_price = i
            pricey_station = station_number

    average_price = total_price / len(station_price_list)

    # Cheapest prices are displayed to user.
    print(f"The cheapest is station #{cheapest_station} at ${cheapest_price}")
    print(f"The most expensive is station #{pricey_station} at ${high_price}")
    print(f"The average price is ${average_price}")

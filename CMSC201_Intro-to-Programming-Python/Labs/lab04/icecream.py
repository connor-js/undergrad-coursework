ice_cream_flavors = ["vanilla", "strawberry", "chocolate"]
toppings = ["carmel", "marshmellow", "gummi bears"]

for i in ice_cream_flavors:
    if i != "strawberry":
        for x in toppings:
            print("{} is tasty with {}".format(i, x))
    else:
            print("Strawberry is fine on its own")
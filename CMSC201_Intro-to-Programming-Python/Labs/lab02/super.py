class_type = input("please enter your major: ")


if class_type == "CMSC" or class_type == "CMPE":
    print("You need to earn at least a B for cmsc 201 to count")
else:
    print("You need to earn at least a c for cmsc 201 to count")

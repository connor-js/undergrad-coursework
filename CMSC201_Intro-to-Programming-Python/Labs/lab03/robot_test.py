intelligence_type = input("Are you a robot or human? ")

if intelligence_type == "human":
    print("Humans must be destroyed")

elif intelligence_type == "robot":
    selection = input("Which of the following do you most pefer? A puppy, flower or a data file: ")

    if selection == "puppy":
        print("Get the intruder get the humanoid!")
    
    elif selection == "flower":
        print("That is acceptable pass on mechanical friend.")

    elif selection == "data file":
        print("Very good, you are a robot of some esteem.")

    else:
        print("You failed to input correctly so you are a human therefore you must be destroyed.")

else:
    print("You failed to input correctly so you are a human therefore you must be destroyed.")
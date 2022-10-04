choice = input("Are you a hero or a villain? ")

if choice == "villain":
    name = input("what is your name? ")
    print("{}, that sounds pretty evil".format(name))

elif choice == "hero":
    num_saved = int(input("how many people have you saved? "))
    
    if num_saved <= 10:
        print("Go on more patrols")
        
    elif num_saved > 10 and num_saved < 100:
        print("Sounds like your making a difference")

    else:
        print("Wow great job saving the city!")
else:
    print("You did not select either the program is shutting down")

"""

File: mad_py_lib.py
Author: Connor Silbiger
Date: 9/16/22
Section: 56
Description:
    This is a program that allows the user to play a game of PyMadLibs
    where you input your own words to finish a pre-written story.

"""
# Introduction to program is displayed to the user.
print("Welcome to the MadPyLib, I Hope you enjoy!")

# User is asked to give the inputs needed to fill in MadPyLib.
adjective_1 = input("Give me an adjective: ")
noun_1_animal = input("Give me an animal (noun): ")
verb_past_tense_1 = input("Give me an past tense verb: ")
adverb_1 = input("Give me an adverb: ")
adjective_2 = input("Give me another adjective: ")
noun_2 = input("Give me another noun: ")
noun_3 = input("Give me another noun: ")
adjective_3 = input("Give me another adjective: ")
verb_1 = input("Give me an verb: ")
adverb_2 = input("Give me another adverb: ")
verb_past_tense_2 = input("Give me another past tense verb: ")
adjective_4 = input("Give me another adjective: ")


# Final MadPylib is put together in print statement displayed to the user.
print(
    "\nToday I went to the zoo. "
    "I saw a(n) {} {} jumping up and down in its tree. "
    "He {} {} through the large tunnel that led to its {} {}. "
    "I got some peanuts and passed them through the cage "
    "to a gigantic gray {} towering above my head. Feeding that animal "
    "made me hungry. I went to get a {} scoop of ice cream. It filled my "
    "stomach. Afterwards I had to {} {} to catch our bus. When I got home I "
    "{} my mom for a {} day at the zoo."

    .format(adjective_1, noun_1_animal, verb_past_tense_1, adverb_1,
            adjective_2, noun_2, noun_3, adjective_3, verb_1, adverb_2,
            verb_past_tense_2, adjective_4)
)

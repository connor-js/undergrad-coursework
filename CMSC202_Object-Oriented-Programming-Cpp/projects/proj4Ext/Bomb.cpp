/***********************************************************
 ** File:    Bomb.cpp
 ** Project: CMSC 202 - Project 4
 ** Author:  Connor Silbiger
 ** Date     3/31/2023
 ** Section: N/A
 ** This file contains the cpp file of the Bomb class
 **********************************************************/

#include "Bomb.h"

// Global variables are defined.
Bloon* newBloon; // Pointer to new Ballon that is created

Bomb::Bomb() : Monkey(){}

Bomb::Bomb(string type, int damage, int location) : Monkey(type, damage, location){}

Bomb::~Bomb(){}

int Bomb::Attack(vector<Bloon*> Bloons){
    // Necessary variables are defined
    unsigned int vectorSize = Bloons.size(); // Size of the bloon vector.
    int damageDone = 0; // total damage done by bloon.
    int bloonsPopped = 0; // Number of bloons popped.

    // Loop runs for every bloon.
    for (unsigned int i = 0; i < vectorSize; i++){
        // Runs if locations of bloon and monkey match 
        if (Bloons.at(i)->GetLocation() == GetLocation()){
            // Displays to user that bomb has fired.
            cout << "The Bomb monkey fires a canon ball!!" << endl;

            // Runs if Bloon is of basic type
            if (Bloons.at(i)->GetColor() != "lead" and Bloons.at(i)->GetColor() != "zebra"){
                // Damage done is reset
                damageDone = 0;

                // Adjusts damage done for boomerang being thrown and returning.
                damageDone += GetDamage() * 2;

                // Baloons are popped and counter for bloons popped keeps track of this.
                bloonsPopped += Bloons.at(i)->Pop(damageDone);
            }

            else if (Bloons.at(i)->GetColor() == "lead"){
                // Outputs to the user that the boomerang has been thrown and then that
                // bloon couldnt be broken because it was lead.
                cout << "The lead bloon has popped." << endl;
                cout << "It releases a black bloon in its place." << endl;

                // Increments number of bloons popped
                bloonsPopped += Bloons.at(i)->Pop(damageDone);
            }

            // Runs if the bloon is a zebra color.
            else if (Bloons.at(i)->GetColor() == "zebra"){
                // Outputs to the user that the boomerang has been thrown and then that
                // bloon couldnt be broken because it is zebra type.
                cout << "The canon ball could not pierce the zebra bloon." << endl;
            }
            
        }
    }

        // Amount of damage done is returned so it can be used of calculation.
        return bloonsPopped;
    }
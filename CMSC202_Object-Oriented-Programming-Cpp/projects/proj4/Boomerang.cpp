/***********************************************************
 ** File:    Boomerang.cpp
 ** Project: CMSC 202 - Project 4
 ** Author:  Connor Silbiger
 ** Date     3/31/2023
 ** Section: N/A
 ** This file contains the cpp file of the Boomerang class
 **********************************************************/


#include "Monkey.h"
#include "Boomerang.h"
#include "Game.h"

Boomerang::Boomerang() : Monkey(){}

Boomerang::Boomerang(string type, int damage, int location) : Monkey(type, damage, location){}

Boomerang::~Boomerang(){}

int Boomerang::Attack(vector<Bloon*> Bloon){
    // Necessary variables are defined
    unsigned int vectorSize = Bloon.size(); // Size of the bloon vector.
    int damageDone = 0; // total damage done by bloon.
    int bloonsPopped = 0; // Number of bloons popped.

    // Loop runs for every bloon.
    for (unsigned int i = 0; i < vectorSize; i++){
        // Runs if locations of bloons match 
        if (Bloon.at(i)->GetLocation() == GetLocation()){
            // Outputs to the user that the boomerang has been thrown.
            cout << "The boomerang monkey throws its boomerang!" << endl;
            
            // Damage done is reset
            damageDone = 0;

            // Adjusts damage done for boomerang being thrown and returning.
            damageDone += GetDamage() * 2;

            // Baloons are popped and counter for bloons popped keeps track of this.
            bloonsPopped += Bloon.at(i)->Pop(damageDone);
        }
    }
    // Amount of damage done is returned so it can be used of calculation.
    return bloonsPopped;
}
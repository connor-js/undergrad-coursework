/***********************************************************
 ** File:    Dart.cpp
 ** Project: CMSC 202 - Project 4
 ** Author:  Connor Silbiger
 ** Date     3/31/2023
 ** Section: N/A
 ** This file contains the cpp file of the Dart class
 **********************************************************/


#include "Monkey.h"
#include "Dart.h"
#include "Game.h"

Dart::Dart() : Monkey(){}

Dart::Dart(string type, int damage, int location) : Monkey(type, damage, location){}

Dart::~Dart(){}

int Dart::Attack(vector<Bloon*> Bloon){
    // Necessary variables are defined
    int damageDone = 0; // total damage done by bloon.
    bool dartUsed = false; // Shows if dart has already been thrown
    unsigned int vectorSize = Bloon.size(); // Size of the vector

    // Loop runs for every bloon.
    for (unsigned int i = 0; i < vectorSize; i++){
        // Runs if locations of bloons match and not attacking bloon thats already popped.
        if (Bloon.at(i)->GetLocation() == GetLocation() and dartUsed == false and
        Bloon.at(i)->GetHealth() > 0){
            // Outputs to the user that the dart has been thrown.
            cout << "The dart monkey throws its dart!" << endl;

            // Gets the damage done
            damageDone = GetDamage();

            // Baloons are popped and counter for bloons popped keeps track of this
            // and dart used is set to true so it can't attack more than one bloon.
            damageDone += Bloon.at(i)->Pop(damageDone);
            dartUsed = true;
        }
    }
    // Returns damage done for calculations.
    return damageDone;
}
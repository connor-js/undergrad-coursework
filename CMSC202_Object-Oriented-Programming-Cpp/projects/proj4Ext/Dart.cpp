/***********************************************************
 ** File:    Dart.cpp
 ** Project: CMSC 202 - Project 4
 ** Author:  Connor Silbiger
 ** Date     3/31/2023
 ** Section: N/A
 ** This file contains the cpp file of the Dart class
 **********************************************************/

#include "Dart.h"

Dart::Dart() : Monkey(){}

Dart::Dart(string type, int damage, int location) : Monkey(type, damage, location){}

Dart::~Dart(){}

int Dart::Attack(vector<Bloon*> Bloons){
    // Necessary variables are defined
    int damageDone = 0; // total damage done by bloon.
    bool dartUsed = false; // Shows if dart has already been thrown
    unsigned int vectorSize = Bloons.size(); // Size of the vector

    // Loop runs for every bloon.
    for (unsigned int i = 0; i < vectorSize; i++){
        // Runs if locations of bloons match and dart is not attacking alreeady popped bloon.
        if (Bloons.at(i)->GetLocation() == GetLocation() and dartUsed == false and 
        Bloons.at(i)->GetHealth() > 0){
            // Outputs to the user that the dart has been thrown.
            cout << "The dart monkey throws its dart!" << endl;

            // Runs if bloon is of a basic type.
            if (Bloons.at(i)->GetColor() != "lead" and Bloons.at(i)->GetColor() != "zebra"){
                // Gets the damage done
                damageDone = GetDamage();

                // Baloons are popped and counter for bloons popped keeps track of this
                // and dart used is set to true so it can't attack more than one bloon.
                damageDone += Bloons.at(i)->Pop(damageDone);
                dartUsed = true;
            }

            // Runs if bloon is a zebra or lead type that dart can't pierce.
            else{
                // Outputs to the user that the dart has been thrown and that
                // it could not pierce the bloon.
                cout << "The dart could not pierce the zebra bloon." << endl;

                // Sets dart as used so monkey cannot attack again.
                dartUsed = true;
            }
        }
    }

    // Returns damage done for calculations.
    return damageDone;
}
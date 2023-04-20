/***********************************************************
 ** File:    Bomb.cpp
 ** Project: CMSC 202 - Project 4
 ** Author:  Connor Silbiger
 ** Date     3/31/2023
 ** Section: N/A
 ** This file contains the cpp file of the Bomb class
 **********************************************************/

#include "Bomb.h"

Bomb::Bomb() : Monkey(){}

Bomb::Bomb(string type, int damage, int location) : Monkey(type, damage, location){}

Bomb::~Bomb(){}

int Bomb::Attack(vector<Bloon*> Bloon){
    // Necessary variables are defined.
    unsigned int vectorSize = Bloon.size(); // Size of the vector.
    int damageDone = 0; // total damage done by bloon.
    int bloonsPopped = 0; // Number of bloons popped.

    // Loop runs for every bloon.
    for (unsigned int i = 0; i < vectorSize; i++){
        // Runs if locations of bloons match. 
        if (Bloon.at(i)->GetLocation() == GetLocation()){
            // Outputs to the user that the canon has been shot.
            cout << "The bomb monkey fires a canon ball!" << endl;

            // DamageDone is reset
            damageDone = 0;

            // Gets the bloons health then adjusts health and damage done.
            // for bomb exploding.
            damageDone += GetDamage();

            // Baloons are popped and counter for bloons popped keeps track of this.
            bloonsPopped += Bloon.at(i)->Pop(damageDone);
        }
    }
    // Amount of damage done is returned so it can be used of calculation.
    return bloonsPopped;
}
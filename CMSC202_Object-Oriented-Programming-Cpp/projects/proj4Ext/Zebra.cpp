/***********************************************************
 ** File:    Zebra.cpp
 ** Project: CMSC 202 - Project 4
 ** Author:  Connor Silbiger
 ** Date     3/31/2023
 ** Section: N/A
 ** This file contains the cpp file of the Zebra class
 **********************************************************/

// Includes necessary files
#include "Zebra.h"

Zebra::Zebra() : Bloon(){}

Zebra::Zebra(int health, int location) : Bloon(health, location){
    // Sets color/type of bloon to lead
    m_color = "zebra";
}

Zebra::~Zebra(){}

int Zebra::Pop(int damage){
    // Bloon turns into black bloons when damaged so pop sets
    // health to zero so it can be removed.
    SetHealth(0);

    // Returns one to show that bloon has popped.
    return 1;
}

string Zebra::GetColor(){
    return m_color;
}
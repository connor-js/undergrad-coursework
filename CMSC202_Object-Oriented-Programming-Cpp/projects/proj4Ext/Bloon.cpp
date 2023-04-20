/***********************************************************
 ** File:    Bloon.cpp
 ** Project: CMSC 202 - Project 4
 ** Author:  Connor Silbiger
 ** Date     3/31/2023
 ** Section: N/A
 ** This file contains the cpp file of the Bloon class
 **********************************************************/

#include "Bloon.h"

Bloon::Bloon(){
    m_health = 1;
    m_location = 0;
}

Bloon::Bloon(int health, int location){
    m_health = health;
    m_location = location;
}

Bloon::~Bloon(){}

int Bloon::GetHealth(){
    // Gets and returns Health.
    return m_health;
}

void Bloon::SetHealth(int newHealth){
    m_health = newHealth;
}

int Bloon::GetLocation(){
    // Gets and returns damage.
    return m_location;
}

void Bloon::SetLocation(int newLocation){
    // Sets passed location as new location.
    m_location = newLocation;
}

ostream& operator<<(ostream &output, Bloon &Bloon){
    // Outputs health and locations of balloon.
    output << " Color: " << Bloon.GetColor();
    output << " Health: " << Bloon.m_health << endl;
    return output;
}
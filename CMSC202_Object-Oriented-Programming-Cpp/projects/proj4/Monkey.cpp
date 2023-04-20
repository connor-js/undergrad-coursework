/***********************************************************
 ** File:    Monkey.cpp
 ** Project: CMSC 202 - Project 4
 ** Author:  Connor Silbiger
 ** Date     3/31/2023
 ** Section: N/A
 ** This file contains defined functions of the Monkey class
 **********************************************************/

#include "Monkey.h"


Monkey::Monkey(){
    m_type = "default";
    m_damage = 1;
    m_location = 1;
}

Monkey::Monkey(string type, int damage, int location){
    m_type = type;
    m_damage = damage;
    m_location = location;
}

Monkey::~Monkey(){}

int Monkey::GetDamage(){
    // Finds and returns damage.
    return m_damage;
}

string Monkey::GetType(){
    // Finds and returns type.
    return m_type;
}

int Monkey::GetLocation(){
    // Finds and returns location.
    return m_location;
}

void Monkey::SetDamage(int damage){
    // Takes new damage.
    m_damage = damage;
}

void Monkey::SetType(string type){
    // Takes new type
    m_type = type;
}

void Monkey::SetLocation(int location){
    // Takes new location
    m_location = location;
}

ostream& operator<<(ostream &output, Monkey &Monkey){
    // Outpute the type, damage and locatation of the monkey.
    output << Monkey.m_type << ") ";
    output << "Location: " << Monkey.m_location + 1;
    output << " Damage: " << Monkey.m_damage;
    return output;
}
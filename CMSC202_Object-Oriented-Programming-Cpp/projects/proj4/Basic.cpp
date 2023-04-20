/***********************************************************
 ** File:    Basic.cpp
 ** Project: CMSC 202 - Project 4
 ** Author:  Connor Silbiger
 ** Date     4/6/2023
 ** Section: N/A
 ** This file contains the cpp file of the Basic class
 **********************************************************/

#include "Basic.h"

Basic::Basic() : Bloon(){}

Basic::Basic(int health, int location) : Bloon(health, location){
    if (health == red + 1){
        m_color = "red";
    }
    
    // Runs if remaining health is equal to blue.
    else if (health == blue + 1){
        m_color = "blue";
    }

    // Runs if remaining health is equal to green.
    else if (health == green + 1){
        m_color = "green";
    }

    // Runs if remaining health is equal to yellow.
    else if (health == yellow + 1){
        m_color = "yellow";
    }

    // Runs if remaining health is equal to pink.
    else if (health == pink + 1){
        m_color = "pink";
    }

    // Runs if remaining health is larger than pink.
    else{
        m_color = "black";
    }
}

Basic::~Basic(){}

int Basic::Pop(int damage){
    // Necessary variables are defined.
    int remainingHealth; // Health remaining after bloon is damaged.
    int numPopped; // Number of bloons popped.
    string originalColor = GetColor(); // Original health of the bloon.

    // Runs if damage done is equal to or more than health left in bloon.
    if (GetHealth() <= damage){
        // Sets number popped to the remaing health and updates bloon health.
        numPopped = GetHealth();
        SetHealth(0);

        // Displays to user that the bloon has popped
        cout << "The " << originalColor << " bloon popped!" << endl;
        cout << "The bloon is now gone." << endl;
    }

    // Runs if there is more health remaing then damage done.
    else if (GetHealth() > damage){
        // Sets nuber popped to the damage done.
        numPopped = damage;

        // Remaing health is calculated then updated
        remainingHealth = GetHealth() - damage;
        SetHealth(remainingHealth);

        // Remaining health then updated to account for enum.
        remainingHealth -= 1;

        // Uses remaining health to determine calculator
        // Runs if remaining health is equal to red
        if (remainingHealth == red){
            m_color = "red";
        }
        
        // Runs if remaining health is equal to blue
        else if (remainingHealth == blue){
            m_color = "blue";
        }

        // Runs if remaining health is equal to green
        else if (remainingHealth == green){
            m_color = "green";
        }

        // Runs if remaining health is equal to yellow
        else if (remainingHealth == yellow){
            m_color = "yellow";
        }

        // Runs if remaining health is equal to pink
        else if (remainingHealth == pink){
            m_color = "pink";
        }

        // Runs if remaining health is larger than pink
        else{
            m_color = "black";
        }

        // Runs if a bloon has been popped
        if (GetColor() != "black"){
            cout << "The " << originalColor << " bloon has popped!" << endl;
            cout << "The bloon is now " << GetColor() << "." << endl;
        }
    }

    // Returns the number of bloons popped for calculations
    return numPopped;
}

string Basic::GetColor(){
    return m_color;
}
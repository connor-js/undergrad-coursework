/*
Title: lab1
Author: Connor Silbiger
Date: 2/10/23
Description: Game were user inputs a dogs name and age
then selects activites to do with said dog three times.
*/

#include<iostream>
#include<string>
using namespace std;

int main() {
    // Variables are defined for future input.
    string dog_name;
    int dog_age;
    int chosen_action;

    // Dog name is input.
    cout<< "What is your dog's name? " << endl;
    getline(cin, dog_name);

    // While loop ensures do does not have no name.
    while(dog_name == ""){
        cout<< "Your dog must have a name, enter again: " << endl;
        cin.clear();
        getline(cin, dog_name);
    }

    // The dog's age is input.
    cout<< "What is your dog's age? " << endl;
    cin >> dog_age;

    // While loop ensures that dog has a proper age.
    while(cin.fail() or dog_age > 25 or dog_age < 1){
        cout<< "That is not a reallistic age for a dog, enter again: " << endl;
        cin.clear();
        cin.ignore(256, '\n');
        cin >> dog_age;
    }

    // For loop runs three times to give user activities to pick from.
    for (int i = 0; i < 3; i++){
        // Options are displayed and user told to pick.
        cout<< "What would you like to do?"<< endl;
        cout<< "1) Play fetch with " << dog_name << endl;
        cout<< "2) Feed " << dog_name << endl;
        cout<< "3) Pet " << dog_name << endl;

        // Option is selected.
        cin >> chosen_action;

        // While loops runs to ensure correct input.
        while(cin.fail() or chosen_action > 3 or chosen_action < 1){
            cout<< "Please select an available option" << endl;
            cin.clear();
            cin.ignore(256, '\n');
            cin >> chosen_action;
        }
        
        // If statements used to output text based on selection
        // Text for selection 1.
        if(chosen_action == 1){
            cout<< dog_name << " gets the stick and returns to you!" << endl;
        }

        // Text for selection 2.
        else if(chosen_action == 2){
            cout<< dog_name << " hungrily eats their food." << endl;
        }

        // Text for selection 3.
        else
            cout<< "You happily pet " << dog_name << endl;
    }

    // Closing statement is output.
    cout<< "You are a great pet owner! Good-bye" << endl;

    // Program is ended.
    return 0;
}
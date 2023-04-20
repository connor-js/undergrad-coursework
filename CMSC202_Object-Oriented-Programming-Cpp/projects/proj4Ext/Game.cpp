/***********************************************************
 ** File:    Game.cpp
 ** Project: CMSC 202 - Project 4
 ** Author:  Connor Silbiger
 ** Date     3/31/2023
 ** Section: N/A
 ** This file contains the cpp file of the Game class
 **********************************************************/

//Includes of required classes
#include "Game.h"


Game::Game(){
    // Basic stats for the round amount of money and amount of lives are set.
    m_curRound = START_ROUND;
    m_curMoney = START_MONEY;
    m_curLife = START_LIFE;
}

Game::~Game(){
    // Runs loop for each monkey.
    for (unsigned int i = 0; i < m_monkeys.size(); i++){
            delete m_monkeys.at(i);
            m_monkeys.at(i) = nullptr;
    }
    // Emptys the vector
    m_monkeys.clear();

    // Runs loop for each bloon.
    for (unsigned int j = 0; j < m_bloons.size(); j++){
            delete m_bloons.at(j);
            m_bloons.at(j) = nullptr;
    }
    // Emptys the vector
    m_bloons.clear();
}

void Game::PrintMap(){
    // Necessary variables defined
    bool hasOutput; // tells whether a monkey or balloon has been output

    // Runs loop for each location.
    for (int i = 0; i < PATH_LENGTH; i++){
        // Displays to the user that they are receiving info about monkeys.
        cout << "** Location " << i + 1 << "**" << endl;
        cout << "--Monkeys--" << endl;
        hasOutput = false;

        // Runs loop for each monkey.
        for (unsigned int j = 0; j < m_monkeys.size(); j++){
            // Checks if monkey is in location.
            if (m_monkeys.at(j)->GetLocation() == i){
                // Outputs info about the monkey.
                cout << *m_monkeys.at(j) << endl;
                hasOutput = true;
            }
        }
        // Runs if their are no monkeys in location
        if (hasOutput == false){
            // Displays to user no monkeys are in location
            cout << "None" << endl;
        }

        // Displays to the user that they are receiving info about balloons.
        cout << "--Bloons--" << endl;
        hasOutput = false;
        
        // Runs loop for each balloon.
        for (unsigned int k = 0; k < m_bloons.size(); k++){
            // Checks if balloon is in location.
            if (m_bloons.at(k)->GetLocation() == i){
                // Outputs info about the balloon.
                cout << *m_bloons.at(k) << endl;
                hasOutput = true;
            }
        }
        // Runs if their are no balloons in location
        if (hasOutput == false){
            // Displays to user no balloons are in location
            cout << "None" << endl;
        }
    }
}

void Game::ImproveMonkey(){
    // Neccesary variables are defined
    int chosenMonkey = -1; // The monkey chosen.
    int newDamage = 0; // The new damage monkey will do. 

    // Checks if user has no monkeys to upgrade.
    if (m_monkeys.size() == 0){
        // Tells user they have no monkeys to upgrade.
        cout << "No monkeys to upgrade" << endl;
    }

    // Runs if user has any monkeys to upgrade
    else{
        // Runs until user inputs an existing monkey
        while (chosenMonkey > int(m_monkeys.size()) -1 or chosenMonkey < 0){
            // Asks user what monkey they want to upgrade.
            cout << "Which monkey would you like to improve (1-" << m_monkeys.size() << ")" << endl;

            // Starts outputting all available options.
            for (unsigned int j = 0; j < m_monkeys.size(); j++){
                // Outputs info about the monkey.
                cout << j + 1 << ". " << *m_monkeys.at(j) << endl;
                }

            // User inputs monkey they would like to select.
            // Value is subtracted to account for the array
            cin >> chosenMonkey;
            chosenMonkey -= 1;
        }

        // Runs if user can afford bloon
        if (m_curMoney >= COST_IMPROVE){
            // Selected monkey is improved
            newDamage = m_monkeys.at(chosenMonkey)->GetDamage() + IMPROVE_VALUE;
            m_monkeys.at(chosenMonkey)->SetDamage(newDamage);

            // Users money is subtracted
            m_curMoney -= COST_IMPROVE;

            // Info about upgrade is displayed to the user
            cout << m_monkeys.at(chosenMonkey)->GetType() << " in location " << m_monkeys.at(chosenMonkey)->GetLocation() + 1 << " upgraded!" << endl;
        }

        // Runs if user cannot afford the upgrade
        else{
            // Tells user they are unable to afford the upgrade.
            cout << "Unable to proceed! You cannot afford the upgrade." << endl;
        }
    }   
}

void Game::BuyMonkey(){
    // Necessary variables are defined
    int selectedMonkey = -1; // Monkey user enters to be bought

    // While loop is used to make sure that user selectes a monkey.
    while (selectedMonkey < 1 or selectedMonkey > 4){
        // User is displayed monkeys they could buy or cancel option
        cout << "What type of monkey would you like to buy?" << endl;
        cout << "1) Dart Monkey" << endl;
        cout << "2) Boomerang Monkey" << endl;
        cout << "3) Bomb Monkey" << endl;
        cout << "4) Cancel" << endl;

        // User selcects the monkey they would like to use
        cin >> selectedMonkey;
    }

    // Runs if the user selects the dart monkey.
    if (selectedMonkey == 1){
        // Runs if user can afford the dart monkey
        if (m_curMoney >= COST_DART){
            // Creates dart monkey and adds it to vector then
            // removes money for purchase
            PlaceMonkey(selectedMonkey);
            m_curMoney -= COST_DART;
        }

        // Runs if the user cannot afford the monkey
        else{
            cout << "Unable to proceed! You cannot afford the monkey." << endl;
        }
    }

    // Runs if the user selects the Boomerang monkey.
    else if (selectedMonkey == 2){
        // Runs if user can afford the boomerang monkey
        if (m_curMoney >= COST_BOOMERANG){
            // Creates boomerang monkey and adds it to vector then
            // removes money for purchase
            PlaceMonkey(selectedMonkey);
            m_curMoney -= COST_BOOMERANG;
        }

        // Runs if the user cannot afford the monkey
        else{
            cout << "Unable to proceed! You cannot afford the monkey." << endl;
        }
    }

    // Runs if the user selects the bomb monkey.
    else if (selectedMonkey == 3){
        // Runs if user can afford the bomb monkey
        if (m_curMoney >= COST_BOMB){
            // Creates bomb monkey and adds it to vector then
            // removes money for purchase
            PlaceMonkey(selectedMonkey);
            m_curMoney -= COST_BOMB;
        }

        // Runs if the user cannot afford the monkey
        else{
            cout << "Unable to proceed! You cannot afford the monkey." << endl;
        }
    }

    // Runs if user decided to cancel
    else if (selectedMonkey == 4){
        // Displayes to user they have cancelled.
        cout << "Cancelled, No monkey bought." << endl;
    }
}

void Game::PlaceMonkey(int choice){
    // Necessary variables are defined.
    int locationChoice = -1; // Location user wants to place monkey.
    Monkey* newMonkey; // New monkey being created.

    // Runs until user has selected existing location for monkey.
    while (locationChoice < 1 or locationChoice > PATH_LENGTH){
        cout << "Which location would you like place monkey? (1-" << PATH_LENGTH << ")" << endl;

        // Takes in input for location.
        cin >> locationChoice;
    }

    // Runs if user has selected to make dart monkey.
    if (choice == 1){
        // Dynamically allocates space for monkey and adds to vector.
        newMonkey = new Dart("Dart", DAMAGE_DART, locationChoice - 1);
        m_monkeys.push_back(newMonkey);

        // Displays message to user telling them monkey was successfully created.
        cout << "Complete! New Dart monkey created in location " << locationChoice << endl;
    }

    // Runs if user has selected to make boomerang monkey.
    else if (choice == 2){
        // Dynamically allocates space for monkey and adds to vector.
        newMonkey = new Boomerang("Boomerang", DAMAGE_BOMB, locationChoice - 1);
        m_monkeys.push_back(newMonkey);

        // Displays message to user telling them monkey was successfully created.
        cout << "Complete! New Booomerang monkey created in location " << locationChoice << endl;
    }

    // Runs if user has selected to make bomb monkey.
    else if (choice == 3){
        // Dynamically allocates space for monkey and adds to vector.
        newMonkey = new Bomb("Bomb", DAMAGE_DART, locationChoice - 1);
        m_monkeys.push_back(newMonkey);

        // Displays message to user telling them monkey was successfully created.
        cout << "Complete! New Bomb monkey created in location " << locationChoice << endl;
    }
}

void Game::StartGame(){
    // Necessary variables are defined
    int continueCheck = 0; // Check used to determine if program should end.

    // Displays welcoming message to the user
    cout << "Welcome to UMBC Bloons!" << endl;

    // Runs until user has run out of lives or quits the game.
    // and the machine returns 1
    while(continueCheck != 1){
        // Runs main menu
        continueCheck = MainMenu();
    }

    // Displays thank you message to user for playing game
    cout << "Thank you for playing the game!" << endl;
}

int Game::MainMenu(){
    // Necessary variable are defined
    int usersChoice = -1; // Users selection for what they want to do in menu.

    while (usersChoice < 1 or usersChoice > 6){
        // Displays the options user can pick.
        cout << "What would you like to do?" << endl;
        cout << "1) View map" << endl;
        cout << "2) Buy new monkey" << endl;
        cout << "3) Improve existing monkey" << endl;
        cout << "4) Progress round" << endl;
        cout << "5) Check Stats" << endl;
        cout << "6) Quit" << endl;

        // Get input for what user would like to do.
        cin >> usersChoice;
    }

    // Runs if user has no lives left.
    if (m_curLife <= 0){
        // Displays to user they have the game.
        cout << "You lose! You have run out of lives" << endl;

        // Retruns value to signal program to stop running.
        return 1;
    }

    switch (usersChoice){
        // Runs if user chooses to view the map.
        case 1:
            // Displays the map of the game to user.
            PrintMap();
            break;

        // Runs if user chooses to buy a new monkey.
        case 2:
            // Starts process of buying a monkey.
            BuyMonkey();
            break;

        // Runs if user chooses to imporve an existing monkey.
        case 3:
            // Starts process of improving a monkey.
            ImproveMonkey();
            break;

        // Runs if user chooses to progress the round.
        case 4:
            // Starts the round.
            PlayRound();
            break;

        // Runs if user chooses to check their stats.
        case 5:
            // Displays stats of the game to the user.
            Stats();
            break;

        // Runs if user chooses to exit the game.
        case 6:
            // Retruns value to signal program to stop running.
            return 1;
    }
    // Returns 0 to signal program to continue.
    return 0;
}

void Game::Stats(){
    // Displays to user that they are about to see stats
    cout << "**CURRENT STATS**" <<endl;

    // Displays to the different statistics.
    cout << "Current round: " << m_curRound << endl;
    cout << "Monkeys working: " << m_monkeys.size() << endl;
    cout << "Current Money: " << m_curMoney << endl;
    cout << "Current Life: " << m_curLife << endl;
}

void Game::PlayRound(){
    // Displays to the user that they are at the start of the round.
    cout << "Starting round " << m_curRound << "..." << endl;

    // Bloons for the round are loaded into the game and monkeys attack.
    PopulateBloons();
    ResolveBattle();

    // Removes the popped balloons then moves the remaining to next location
    RemovePopped();
    RemovePopped();
    RemovePopped();
    RemovePopped();
    RemovePopped();

    MoveBloons();

    // Checks path to see if any balloons made it past final location, removes
    // the users health if so
    CheckPath();
    CheckPath();
    CheckPath();
    CheckPath();
    CheckPath();

    // Displays to the user that the round has ended.
    cout << "Round " << m_curRound << " completed!" << endl;

    // Increments current round.
    m_curRound += 1;
}

void Game::PopulateBloons(){
    // Necessary variables are defined.
    Bloon* newBalloon; // Pointer to new Ballon that is created

    // Runs creating new bloon for round number count.
    for (int i = 0; i < m_curRound; i++){
        // Runs while bloon health is less than or equal to ten.
        if (i+1 < 11){
            // New basic bloon is created that has the health of point coming up to round.
            newBalloon = new Basic(i+1, START_BLOON);
            m_bloons.push_back(newBalloon);

            // Displays to the user that a new bloon has appeared.
            cout << "A new " << newBalloon->GetColor() << " bloon appears!" << endl;
        }

        // Runs if bloon health is >= 10 and less than 12
        else if (i+1 >= 10 and i+1 < 12){
            // New led bloon is created that has the health of point coming up to round.
            newBalloon = new Lead(i+1, START_BLOON);
            m_bloons.push_back(newBalloon);

            // Displays to the user that a new bloon has appeared.
            cout << "A new " << newBalloon->GetColor() << " bloon appears!" << endl;
        }

        else{
            // New zebra bloon is created that has the health of point coming up to round.
            newBalloon = new Zebra(i+1, START_BLOON);
            m_bloons.push_back(newBalloon);

            // Displays to the user that a new bloon has appeared.
            cout << "A new " << newBalloon->GetColor() << " bloon appears!" << endl;
        }
    }
}

void Game::ResolveBattle(){
    // Necessary variables are defined.
    int moneyGained; // Money the user gains from popping bloons.
    int bloonsPopped = 0; // Number of baloons popped.
    Bloon* newBalloon; // Pointer to new Ballon that is created

    // Runs for every monkey the user has bought.
    for (unsigned int i = 0; i < m_monkeys.size(); i++){
        // Monkey attacks bloons and number popped is incremented.
        bloonsPopped += m_monkeys.at(i)->Attack(m_bloons);

        // Loops for ever single bloon
        for (unsigned int j = 0; j < m_bloons.size(); j++){
            // Runs if a Bomb breaks a led bloon.
            if (m_monkeys.at(i)->GetLocation() == m_bloons.at(j)->GetLocation() and 
            m_monkeys.at(i)->GetType() == "bomb" and m_bloons.at(j)->GetColor() == "lead"){
                // Creates new bloon that pop results in and adds to vector.
                newBalloon = new Basic(10, m_bloons.at(j)->GetLocation());
                m_bloons.push_back(newBalloon);
            }

            // Runs if a Boomerang breaks a zebra bloon.
            else if (m_monkeys.at(i)->GetLocation() == m_bloons.at(j)->GetLocation() and 
            m_monkeys.at(i)->GetType() == "boomerang" and m_bloons.at(j)->GetColor() == "zebra"){
                // Creates new bloon that pop results in and adds to vector.
                newBalloon = new Basic(10, m_bloons.at(j)->GetLocation());
                m_bloons.push_back(newBalloon);

                // Creates second new bloon that pop results in and adds to vector.
                newBalloon = new Basic(10, m_bloons.at(j)->GetLocation());
                m_bloons.push_back(newBalloon);
            }
        }
    }

    // Money gained is calculated and then returned.
    moneyGained = bloonsPopped * EARN_POP;
    m_curMoney += moneyGained;
}

void Game::RemovePopped(){
    // Necessary variables are defined.
    Bloon* deleteHold; // Holds pointer for bloon that will be deleted.

    // Runs for every bloon that exists.
    for (unsigned int i = 0; i < m_bloons.size(); i++){
        // Checks if it's health is 0 or below.
        if (m_bloons.at(i)->GetHealth() <= 0){
            // Points delete hold to bloon thats being deallocated
            // then removes bloon from vector.
            deleteHold = m_bloons.at(i);
            m_bloons.erase(m_bloons.begin() + i);

            //deallocates memory using delete hold pointer
            delete deleteHold;
            deleteHold = nullptr;
        }
    }
}

void Game::MoveBloons(){
    // Runs for every bloon that exists.
    for (unsigned int i = 0; i < m_bloons.size(); i++){
        // Moves to next location
        m_bloons.at(i)->SetLocation(m_bloons.at(i)->GetLocation() + 1);
    }

    // Displays to user that the bloons have moved.
    cout << "The bloons move along the path." << endl;
}

void Game::CheckPath(){
    // Necessary variables are defined
    Bloon* deleteHold; // Holds pointer for bloon that will be deleted.
    
    // Runs for every bloon that exists.
    for (unsigned int i = 0; i < m_bloons.size(); i++){
        // Runs if bloon has made it past final location
        if (m_bloons.at(i)->GetLocation() > PATH_LENGTH){
            // Removes health from user based on remaining health of bloon.
            m_curLife -= m_bloons.at(i)->GetHealth();

            // Points delete hold to bloon thats being deallocated
            // then removes bloon from vector.
            deleteHold = m_bloons.at(i);
            m_bloons.erase(m_bloons.begin() + i);

            //deallocates memory using delete hold pointer
            delete deleteHold;
            deleteHold = nullptr;
        }
    }
}
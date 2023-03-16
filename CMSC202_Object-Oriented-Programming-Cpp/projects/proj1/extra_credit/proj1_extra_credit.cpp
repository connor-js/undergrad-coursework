/************************************************************
Title: proj1_extra_credit
Author: Connor Silbiger
Date: 2/17/23
Description: Game were user trys to guess the location of
a weather balloon located on an x and y axis (with hints).
************************************************************/

// Namespace is defined and iostream is imported*************
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

// Global constants for the sizes of map*********************
const int MAP_HEIGHT = 10;
const int MAP_LENGTH = 10;

//Glolba constants for searched and unsearched***************
const char SEARCHED_POINT = 'G';
const char UNSEARCHED_POINT = '$';

// Function prototypes are declared**************************
//-----------------------------------------------------------
// Name: guessPoint
// PreCondition:  A 2d array the holds the games map, an
//                that holds the balloons coordinatrs and
//                an arrray the holds gueesed coordinates.
// PostCondition: None, the function is void.
//-----------------------------------------------------------
void guessPoint(char gameMap[MAP_HEIGHT][MAP_LENGTH],
                int balloonCoords[2], int balloonGuess[2]);
//-----------------------------------------------------------
// Name: checkDirection
// PreCondition:  A 2d array the holds the games map, an
//                that holds the balloons coordinatrs and
//                an arrray the holds gueesed coordinates.
// PostCondition: None, the function is void.
//-----------------------------------------------------------
void checkDirection(char gameMap[MAP_HEIGHT][MAP_LENGTH],
                    int balloonCoords[2], int balloonGuess[2]);
//-----------------------------------------------------------
// Name: printMap
// PreCondition:  A 2d array as specified by global constant
//                MAP_HEIGHT and MAP_LENGTH filled with 
//                charchters.
// PostCondition: None, the function is void.
//-----------------------------------------------------------
void printMap(char gameMap[MAP_HEIGHT][MAP_LENGTH]);
//-----------------------------------------------------------
// Name: newMap
// PreCondition:  A 2d array as specified by global constant
//                MAP_HEIGHT and MAP_LENGTH
// PostCondition: None, the function is void.
//-----------------------------------------------------------
void newMap(char gameMap[MAP_HEIGHT][MAP_LENGTH]);
//-----------------------------------------------------------
// Name: randomPoint
// PreCondition:  An array that will hold coordinates
//                for the balloon.
// PostCondition: None, the function is void.
//-----------------------------------------------------------
void randomPoint(int balloonCoords[2]);
//-----------------------------------------------------------
// Name: balloonMove
// PreCondition:  A 2d array the holds the games map, an
//                that holds the balloons coordinatrs and
//                an arrray the holds gueesed coordinates.
// PostCondition: None, the function is void.
//-----------------------------------------------------------
void balloonMove(int balloonCoords[2]);

int main() {
    // Map and coordinate arrays are declared.
    char gameMap[MAP_HEIGHT][MAP_LENGTH];
    int balloonCoords[2];
    int balloonGuess[2];

    // Variable are created for running actual program 
    int userChoice;
    int guessCount = 0;
    bool continuePlay = true;
    char continueChoice = 'y';

    // Map is created via function call and balloon location is set.
    newMap(gameMap);
    randomPoint(balloonCoords);

    // Game plays until user chooses to stop playing.
    do{
        // Runs while user hasn't identified balloon.
        if (balloonGuess[0] != balloonCoords[0] or
            balloonGuess[1] != balloonCoords[1]){
            // User is displayed options
            cout << "What would you like to do?:" << endl;
            cout << "1. Display Map" << endl;
            cout << "2. Guess Location of Balloon" << endl;
            cout << "3. Exit" << endl;

            // User picks an option
            cin >> userChoice;

            // Choices are put into action.
            switch (userChoice){
                // User chooses to print map.
                case 1:
                    printMap(gameMap);
                    break;

                // User chooses to guess a point.
                case 2:
                    // User guess's point then given a hint.
                    guessPoint(gameMap, balloonCoords, balloonGuess);
                    checkDirection(gameMap, balloonCoords, balloonGuess);

                    if (balloonGuess[0] != balloonCoords[0] and
                        balloonGuess[1] != balloonCoords[1]){
                        // Balloon then moves in the wind.
                        balloonMove(balloonCoords);
                        }

                    // Count for number of trys is updated.
                    guessCount += 1;
                    break;

                // User chooses to exit/quit.  
                case 3:
                    cout << "Thank you for using the baloon tracker." << endl;
                    return 0;

                // User types an unacceptable number.
                default:
                    cout << "That is not an acceptable choice" << endl;
            }
        }

        // Runs when user has identified balloon.
        else if (balloonGuess[0] == balloonCoords[0] and
                balloonGuess[1] == balloonCoords[1]){
            // Congratulates user and tells them how many attempts they took.
            cout << "You found the balloon!" << endl;
            cout << "It took you " << guessCount << " guess's" << endl;
            
            // Asks if user would like to play again.
            cout << "Would you like to play again? (y/n)" << endl;
            cin >> continueChoice;

            // Validates the users input
            while (continueChoice != 'y' and continueChoice != 'n'){
                cout << "Please select 'y' or 'n'" << endl;
                cin >> continueChoice;
            }

            // Ends program if they do not want to.
            if (continueChoice == 'n'){
                cout << "Thank you for using the balloon tracker." << endl;
                return 0;

            }

            // Resets game if user chooses to play again.
            else
                guessCount = 0;
                newMap(gameMap);
                randomPoint(balloonCoords);
        }
    }
    while(continuePlay == true);
}


void newMap(char gameMap[MAP_HEIGHT][MAP_LENGTH]){
    // Loop runs for each row of map
    for(int i = 0; i < MAP_HEIGHT; i++){
        // Loop runs for length of map.
        for(int j = 0; j < MAP_LENGTH; j++){
            // Marks with the unsearched sign.
            gameMap[i][j] = UNSEARCHED_POINT;
        }
    }
}


void printMap(char gameMap[MAP_HEIGHT][MAP_LENGTH]){
    // Spacing that fix output map
    cout << "   ";
    
    // Loop that displays x axis cooridinates for user reference.
    for(int k = 0; k < MAP_LENGTH; k++){
        cout << k << " ";
    }
    // More spacing
    cout << endl;

    // Loop runs for the height of map.
    for(int i = 0; i < MAP_HEIGHT; i++){
        // More spacing corrections
        if (i < 10){
            cout << " ";
        }
        // Loop runs for length of map.
        for(int j = 0; j < MAP_LENGTH; j++){
            // Displays y coordinate for user reference.
            if (j == 0){
                cout << i << " ";
            }

            // Outputs whether guessed or not.
            cout << gameMap[i][j] << " ";
        }
    // Breaks each line.
    cout << endl;
    }
}


void randomPoint(int balloonCoords[2]){
    // Variables are declared.
    int randomPoint;

    // Function run to seed random number generator
    srand(time(NULL));

    // Random point is generated in range from 1 to height/length.
    balloonCoords[1] = rand() % (MAP_LENGTH);
    balloonCoords[0] = rand() % (MAP_HEIGHT);
  }


void guessPoint(char gameMap[MAP_HEIGHT][MAP_LENGTH],
                int balloonCoords[2], int balloonGuess[2]){
    // Guess variables are declared.
    int xGuess;
    int yGuess;

    // Do while loop that validates the users input.
    do{
        // User is asked to input their guess for the x-axis value.
        cout << "Please enter a valid x-axis (0-" << MAP_LENGTH - 1
            << "):" << endl;
        cin >> xGuess;

        // User is asked to input their guess for the y-axis value.
        cout << "Please enter a valid y-axis (0-" << MAP_HEIGHT - 1
            << "):"<< endl;
        cin >> yGuess;

        // User is shown their guess is not valid 
        if (yGuess > MAP_HEIGHT - 1 or yGuess < 0 or xGuess >
            MAP_LENGTH - 1 or xGuess < 0){
            cout << "(" << xGuess << "," << yGuess << ") "
            << "is not a possible location on the map" << endl;
        }
    }
    // Runs until user inputs values in the correct range from map.
    while (yGuess > MAP_HEIGHT - 1 or yGuess < 0 or xGuess 
            > MAP_LENGTH - 1 or xGuess < 0);

    // Guess is translated to map.
    gameMap[yGuess][xGuess] = SEARCHED_POINT;

    // Guess placed into array
    balloonGuess[0] = yGuess;
    balloonGuess[1] = xGuess;
}


void checkDirection(char gameMap[MAP_HEIGHT][MAP_LENGTH],
                    int balloonCoords[2], int balloonGuess[2]){
    // User is given directions if the y coordinate is wrong
    if (balloonGuess[0] != balloonCoords[0]){
        if (balloonGuess[0] < balloonCoords[0]){
            cout << "The balloon is south to your guess" << endl;
        }
        else
            cout << "The balloon is north to your guess" << endl;   
    }

    // User is given direction if the y coordinate is correct but
    // the x coordinate is wrong.
    else if (balloonGuess[1] != balloonCoords[1]){
        if (balloonGuess[1] < balloonCoords[1]){
            cout << "The balloon is east to your guess" << endl;
        }
        else
            cout << "The balloon is west to your guess" << endl;   
    }
}


void balloonMove(int balloonCoords[2]){
    // Variables are declared.
    int moveDirection;
    int originalX = balloonCoords[1];
    int originalY = balloonCoords[0];
    bool tryMove = true;

    // Function run to seed random number generator
    srand(time(NULL));

    // Do while loop that validates the users input.
    do{
        // Random point is generated from 1 to 4.
        // Calculations work were 1 = move north, 2 = move east etc...
        moveDirection = rand() % (4) + 1;

        // Balloon moves north.
        if (moveDirection == 1){
            balloonCoords[0] = balloonCoords[0] + 1;
        }

        // Balloon moves east.
        else if (moveDirection == 2){
            balloonCoords[1] = balloonCoords[1] + 1;
        }

        // Balloon moves south.
        else if (moveDirection == 3){
            balloonCoords[0] = balloonCoords[0] - 1;
        }

        // Balloon moves west.
        else if (moveDirection == 4){
            balloonCoords[1] = balloonCoords[1] - 1;
        }

        // Checks if balloon is in illegal location.
        if (balloonCoords[0] > MAP_HEIGHT - 1 or balloonCoords[0] < 0 or
            balloonCoords[1] > MAP_LENGTH - 1 or balloonCoords[1] < 0){
            // Resets location.
            balloonCoords[0] = originalY;
            balloonCoords[1] = originalX;

            tryMove = false;
        }

        else
            // Display message to let user know balloon has moved.
            cout << "The wind blew and balloon changed location" << endl;

            // Loop is ended
            tryMove = false;

        }
    // Runs until baloon has moved to a valid point.
    while (tryMove == true);
}
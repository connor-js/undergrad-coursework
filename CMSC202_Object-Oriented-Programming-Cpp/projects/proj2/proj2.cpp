//Title: proj2.cpp
//Author: Connor Silbiger
//Date: 3/12/2023
//Description: This is main for project 2

#include "Game.h"
#include <iostream>
#include <cstdlib>
#include <string>
#include <ctime>
using namespace std;

int main () {
  srand(time(NULL));
  Game newGame;
  newGame.StartGame();
  return 0;
}

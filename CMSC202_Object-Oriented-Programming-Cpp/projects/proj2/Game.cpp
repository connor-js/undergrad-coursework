//Title: Game.cpp
//Author: Connor Silbiger
//Date: 3/12/2023
//Description: Written out functions of the game header file.

#include <fstream>
#include <iostream>
#include <string>
#include "Ingredient.h"
#include "Shop.h"
#include "Game.h"

//Using default constructor
Game::Game(){
}

void Game::LoadIngredients(){
  int lineCount; //Counts what line of document is being used
  int acrossLineCount; //Counter that helps for input
  int quantity; //Quantity of ingredient owned
  Ingredient newIngredient; //Ingredient created by reading in
  string wholeLine; //Entire line being read
  string name; //Name of the ingredient
  string type; //Type of the ingredient (natural, potion, reagent, legendary)
  string ingredient1; //Required ingredient 1 to create
  string ingredient2; //Required ingredient 2 to create

  //Declares and opens file
  ifstream inputStream;
  inputStream.open("proj2_data.txt");

    //Checks to see if the file exists and was opened
    if (inputStream.is_open()) {
      lineCount = -1;
      quantity = 0;

      //Keeps reading entire line as long as there is another line
      while(getline(inputStream, wholeLine)){
        //Updates counters
        acrossLineCount = 0;
        lineCount += 1;

        //Takes whole line and splits by comma's
        stringstream X(wholeLine);
        while (getline(X, wholeLine, ',')) {
          acrossLineCount += 1;

          //Defines name.
          if (acrossLineCount == 1){
            name = wholeLine;
          }

          //Defines type
          else if (acrossLineCount == 2){
            type = wholeLine;
          }

          //Defines ingredient 1
          else if (acrossLineCount == 3){
            ingredient1 = wholeLine;
          }

          //Defines ingredient 2
          else{
            ingredient2 = wholeLine;
            }
        }
        
        //Creates object and adds to arrays
        newIngredient = Ingredient(name, type, ingredient1, ingredient2, quantity);
        m_ingredients[lineCount] = newIngredient;
        m_myShop.AddIngredient(newIngredient);
      }
    }

    //Finds if file cannot be read and tells user
    else{
      cout << "Unable to open file"; //If the input file does not exist, notifies user
    }

    //Closes stream of input
    inputStream.close(); //Closes the file
  
  //Ends function
  return;
}

void Game::StartGame(){
  string shopName; // The players shops name
  int gameContinue; // Int used as boolean

  //Title and ingredients are loaded and displayed
  GameTitle();
  LoadIngredients();
  cout << PROJ2_SIZE << " ingredients loaded." << endl;

  //User asked for shop name, shop name then stored
  cout << "What is the name of your shop?" << endl;
  getline(cin,shopName);

  //Shop name changed
  m_myShop.SetName(shopName);

  //Program runs until user quits and 5 is returned
  do{
    gameContinue = MainMenu();
  }while(gameContinue != 5);
}

void Game::DisplayIngredients(){
  Ingredient currentIngredient; //Holds the ingredient currently being used

  //For loop runs for every ingredient
  for (int i=0; i<PROJ2_SIZE; i++){
    //Ingredients name and quantity output
    currentIngredient = m_myShop.GetIngredient(i);
    cout << i+1 << ". " << currentIngredient.m_name;
    cout << ", " << currentIngredient.m_quantity << endl;    
    }
}

int Game::MainMenu(){
  int choice; //Option picked by user
  
  //Validation for the input of ingredients
  do{
    //User inputs first ingredient and given option to see
    //a list of ingredients
    cout << "What would you like to do in " << m_myShop.GetName() << "'s shop" <<endl;
    cout << "1. Display your Shop's Ingredients" << endl;
    cout << "2. Search for Natural Ingredients" << endl;
    cout << "3. Attempt to Merge Ingredients" << endl;
    cout << "4. See Score" << endl;
    cout << "5. Quit" << endl;
    cin >> choice;
    
  //Runs while until ingredients are apart of list
  }while(choice < 1 or choice > 5);

  switch(choice){
    case 1:
    DisplayIngredients();
    break;

    case 2:
    SearchIngredients();
    break;

    case 3:
    CombineIngredients();
    break;

    case 4:
    m_myShop.ShopScore();
    break;

    case 5:
    cout << "Thanks for playing UMBC Potion Craft" << endl;
    return 5;
    
  }
  if (m_myShop.GetRank() == 'S'){
    cout << "You Have reached rank S! congrats on winning the game" << endl;
    return 5;
  }

  //Returns 0 to signal not to stop program
  return 0;
  
}

void Game::SearchIngredients(){
  int randomNumber; //Random number in range total number of ingredients
  Ingredient foundIngredient; // Ingredient randomly selected
  bool foundNatural = false; // Bool that checks if ingredient is natural

  //While loop that runs until natural ingredient is found
  while (foundNatural == false){
    //Generates random number and finds ingredient
    randomNumber = (rand() % PROJ2_SIZE);
    foundIngredient = m_myShop.GetIngredient(randomNumber);

    //Checks if it is natural
    if(foundIngredient.m_ingredient1 == "none" and
      foundIngredient.m_ingredient2 == "none"){

      //Increments ingredient when found and displays to user
      m_myShop.IncrementQuantity(foundIngredient);
      cout << "You found a " << foundIngredient.m_name << endl;
      //Ends the loop because natural ingredient found
      foundNatural = true;
      }
  }
}

void Game::CombineIngredients(){
  int choice = 0; //Ingredient index chosen by user
  int recipeIndex; //Index of working recipe
  int indexOne; //Index of first ingredient
  int indexTwo; //Index of second ingredient
  bool bothIngredientsExist; //Check to see if theres enough ingredients
  bool ingredientOneExists; //Check if ingredient 1 quantity > 0
  bool ingredientTwoExists; //Check if ingredient 2 quantity > 0
  string ingredientOne; //First ingredient of recipe
  string ingredientTwo; //Second ingredient of recipe
  Ingredient ingredientOneObject; //Struct containg data for ingredient 1
  Ingredient ingredientTwoObject; //Struct containg data for ingredient 1

  //First ingredient choice is input and subtracted to account for index
  //Index then used to define object one and its name
  RequestIngredient(choice);
  choice -= 1;
  indexOne = choice;
  ingredientOneObject = m_myShop.GetIngredient(choice);
  ingredientOne = ingredientOneObject.m_name;
  
  //Second ingredient choice is input and subtracted to account for index
  //Index then used to define object two and its name
  RequestIngredient(choice);
  choice -= 1;
  indexTwo = choice;
  ingredientTwoObject = m_myShop.GetIngredient(choice);
  ingredientTwo = ingredientTwoObject.m_name;

  //Ingredient recipe is determened or shown to not exist
  recipeIndex = SearchRecipes(ingredientOne, ingredientTwo);
  bothIngredientsExist = m_myShop.CheckQuantity(ingredientOneObject, ingredientTwoObject);

  if (recipeIndex != -1){
    //Checks if shop has ingredients and decrement them if so 
    ingredientOneExists = m_myShop.DecrementQuantity(m_myShop.GetIngredient(indexOne));
    ingredientTwoExists = m_myShop.DecrementQuantity(m_myShop.GetIngredient(indexTwo));
    
    // Checks if user has enough quantity of ingredients for recipe
    if (bothIngredientsExist){
      //New Ingredient incremented
      m_myShop.IncrementQuantity(m_myShop.GetIngredient(recipeIndex));
      //Message displayed to user telling them this
      cout << ingredientOne << " combined with "; 
      cout << ingredientTwo << " to form ";
      cout << m_myShop.GetIngredient(recipeIndex).m_name << endl;
    }
  
    //Checks if user has none of the ingredients needed for recipe
    else if (ingredientOneExists == false and ingredientTwoExists == false){
      //Tells them they have neither of ingredients and can't make item
      cout << "Fail! you do not have ingredients " << ingredientOne << " and " 
          << ingredientTwo << endl;
    }
      
    //Checks if user only has second ingredient of recipe
    else if (ingredientOneExists == false and ingredientTwoExists == true){
      //Tells them missing ingredient two so can't make then increments it back
      cout << "Fail! you are missing the ingredient " << ingredientOne << endl;
      m_myShop.IncrementQuantity(m_myShop.GetIngredient(indexTwo));
    }
  
    //Checks if user only has second ingredient of recipe
    else if (ingredientOneExists == true and ingredientTwoExists == false){
      //Tells them missing ingredient two so can't make then increments it back
      cout << "Fail! you are missing the ingredient " << ingredientTwo << endl;
      m_myShop.IncrementQuantity(m_myShop.GetIngredient(indexOne));
    }
  }
  else{
    //Tells user recipe does not exist
    cout << "Fail! That recipe does not exist" << endl;
  } 
}

int Game::SearchRecipes(string ingredientOne, string ingredientTwo){
  Ingredient newIngredient; //New ingredient that is being created

  for (int i = 0; i < PROJ2_SIZE; i++){
    //ingredient with index i is defined
    newIngredient = m_myShop.GetIngredient(i);

    //Checks if ingredient one matches ingredient one for newIngredient
    //and ingredient two matches ingredient 2
    if(ingredientOne.compare(newIngredient.m_ingredient1) == 0 and 
      ingredientTwo.compare(newIngredient.m_ingredient2) == 0){
      
      //Returns index of ingredient being crafted
      return i;
      }
  
      //Checks if ingredient two matches ingredient one for another item
      //and ingredient one matches ingredient 2
      else if(ingredientTwo.compare(newIngredient.m_ingredient1) == 0 and
        ingredientOne.compare(newIngredient.m_ingredient2) == 0){

      //Returns index of ingredient being crafted via reference
      return i;
      }
  }
  //Returns negative value to imply there are no recipes
  return -1;
}

void Game::RequestIngredient(int &choice){
  //Validation for the input of ingredients
  do{
    //User inputs first ingredient and given option to see
    //a list of ingredients
    cout << "Please enter a valid ingredient" << endl;
    cout << "To list ingredient enter -1" << endl;
    cin >> choice;

    //Displays ingredient data if user asks
    if (choice == -1){
      DisplayIngredients();
    }
    
  //Runs while until ingredients are apart of list
  }while(choice < 1 or choice >= PROJ2_SIZE);
}
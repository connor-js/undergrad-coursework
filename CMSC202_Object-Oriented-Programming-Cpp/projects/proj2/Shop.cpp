//Title: shop.cpp
//Author: Connor Silbiger
//Date: 3/12/2023
//Description: Written out functions of the shop header file.


#include "Shop.h"
#include "Ingredient.h"

Shop::Shop(){
  //Defaults to starter values
  m_shopName = "Default";
  m_numIngredients = 0;
  m_shopRank = 'F';
    
}

Shop::Shop(string name){
  //Defaults to starter values except for the name which is assigned
  //from the passed value.
    SetName(name);
    m_numIngredients = 0;
    m_shopRank = 'F';
}

string Shop::GetName(){
    return m_shopName;
}

void Shop::SetName(string name){
    m_shopName = name;
}

int Shop::CheckIngredient(Ingredient inputIngredient){
  //Iterates through each ingredient
  for (int i = 0; i < PROJ2_SIZE; i++){
    //Checks if ingredient already exists
    if(m_myIngredients[i].m_name == inputIngredient.m_name){
      //Returns index if true
      return i;
    }
  }
  //Returns -1 if ingredient doesen't exist within list
  return -1;

}

void Shop::AddIngredient(Ingredient newIngredient){
  //Find available space in the array and adds new ingredient
  m_myIngredients[m_numIngredients] = newIngredient;
  // increments known number of ingredients
  m_numIngredients += 1;
}

void Shop::IncrementQuantity(Ingredient editedIngredient){
  int ingredientIndex; // index of ingredient in m_myIngredients array
  ingredientIndex = CheckIngredient(editedIngredient); //Finds index
  
  //Increments quantity
  m_myIngredients[ingredientIndex].m_quantity += 1;
}

bool Shop::DecrementQuantity(Ingredient editedIngredient){
  int ingredientIndex; //Index of ingredient in ingredients array
  ingredientIndex = CheckIngredient(editedIngredient); //Finds index

  //Return true and decrements if user has ingredient
  if (m_myIngredients[ingredientIndex].m_quantity > 0){
    m_myIngredients[ingredientIndex].m_quantity -= 1;
    return true;
    }
  
  //Only returns false if user does not have ingredient,
  return false;
}

bool Shop::CheckQuantity(Ingredient firstIngredient,
                        Ingredient secondIngredient){
  
  int ingredientOneIndex; //Index of ingredient one array
  int ingredientTwoIndex; //Index of ingredient two array

  //Index's of ingredients are found
  ingredientOneIndex = CheckIngredient(firstIngredient);
  ingredientTwoIndex = CheckIngredient(secondIngredient);

  //Checks if shop has ingredients
  if (m_myIngredients[ingredientOneIndex].m_quantity > 0 and 
      m_myIngredients[ingredientTwoIndex].m_quantity > 0){
    //User has ingredients so returns true
    return true;
  }
  
  //Returns false is shop doesent have ingredients
  return false;

}

Ingredient Shop::GetIngredient(int ingredientIndex){
  //Ingredient at index for array of ingredients is returned
  return m_myIngredients[ingredientIndex];
}

void Shop::CalcRank(){
  double itemPercentage; //Percentage of total items owned

  //Number of ingredients owned is found and used to caluclate
  //percentage of ingredients owned
  IngredientCount();
  itemPercentage = ((double)m_numIngredients/(double)PROJ2_SIZE)*100;

  //Checks if percentage is high enough to be rank s
  //and assigns rank if so
  if (itemPercentage == RANK_S){
    m_shopRank = 'S';
  }

  //Checks if percentage is high enough to be rank A
  //and assigns rank if so
  else if (itemPercentage >= RANK_A){
    m_shopRank = 'A';
  }

  //Checks if percentage is high enough to be rank B
  //and assigns if so
  else if (itemPercentage >= RANK_B){
    m_shopRank = 'B';
  }

  //Checks if percentage is high enough to be rank C
  //and assign if so
  else if (itemPercentage >= RANK_C){
    m_shopRank = 'C';
  }

  //Checks if percentage is high enough to be rank D
  //and assigns if so
  else if (itemPercentage >= RANK_D){
    m_shopRank = 'D';
  }

  //If other criteria not set defaults to rank F
  else{
    m_shopRank = 'F';
  }
  
}

char Shop::GetRank(){
  //Updates rank
  CalcRank();

  //Returns the users shop rank
  return m_shopRank;
}

int Shop::IngredientCount(){
  int numOfIngredients = 0; //Number of ingredients quantity > 0

  //Iterates through each ingredient
  for (int i = 0; i < PROJ2_SIZE; i++){
    //Checks if ingredient has quantity greater than 0
    if(m_myIngredients[i].m_quantity > 0){
      //Increments number of ingredients
      numOfIngredients += 1;
      }
    }

  //Redifines number of ingredients in stores posession
  m_numIngredients = numOfIngredients;

  //Returns the final count
  return numOfIngredients;
}

void Shop::ShopScore(){
  //New rank is calculated to ensure up to date
  CalcRank();
  
  //Then used to calculate percentage of ingredients shop has
  double percentOwned = ((double)m_numIngredients/(double)PROJ2_SIZE)*100;

  //Shop statistics are output
  cout << "Owned by: " << m_shopName << endl;
  cout << "There are "<< PROJ2_SIZE << " available products" << endl;
  cout << "This shop has " << m_numIngredients << " products in stock" << endl;
  cout << "Which is " << percentOwned << "%" << endl;
  cout << "Shop Rank: " << m_shopRank << endl;
}

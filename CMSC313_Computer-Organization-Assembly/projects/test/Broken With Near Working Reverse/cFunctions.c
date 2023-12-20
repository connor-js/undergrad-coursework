// Inputs the libraries
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Defines the functions
void weave(int selectedIndex, char* messageArray[]){
  // If string is too small to perform swaps returns as is
  if (strlen(messageArray[selectedIndex]) <= 2){return;}

  // Otherwise defines the needed variables
  char* message = messageArray[selectedIndex];
  int messageLength = strlen(messageArray[selectedIndex]);
  int previousIndex = 0;
  char *newMessage = malloc(strlen(message) + 1);
  int newMessageIndex = 0;
  int startAgain = 0;
  int run = 1;

  // Otherwise performs the swapping
  for (int i = 0; i < messageLength - 4; i += 1){
    if (i == startAgain){
      run = 1;
    }
    
    if (run == 1){
      // Inserts the first two character at
      // i and i + 2
      newMessage[newMessageIndex] = message[i];
      newMessage[newMessageIndex + 1] = message[i + 2];
      newMessageIndex += 2;

      // Inaerts the second two characters
      newMessage[newMessageIndex] = message[i + 1];
      newMessage[newMessageIndex + 1] = message[i + 3];
      newMessageIndex += 2;

      // Starts start to later as not to 
      // create duplicates
      startAgain = i + 4;
      run = 0;
    }
  }

  // Adds punctuation and nullptr to end.
  newMessage[newMessageIndex] = message[messageLength - 1];
  newMessage[newMessageIndex + 1] = '\0';
  
  // Frees the old and replaces with new
  free(message);
  messageArray[selectedIndex] = newMessage;
  return;
}

void read(char* messageArray[], int index){
  // Declares needed variables
  int c; // Throwaway variable to clear input buffer
  char *inputString = malloc(100);
  int stringSize = 100;
  int storedChar = 0;
  int stringLength = 0;
  int selectedIndex = index;


  // Checks if invalid index has been input
  if (selectedIndex < 0 || selectedIndex > 9){
    // Outputs error message then returns as unsuccessful
    free(inputString);
    printf("Invalid Index! Unsuccessful Insert\n");
    return;
  }

  // Tells user to input message
  printf("Enter new message: \n");

  // Stores the message in the array constantly adjusting to 
  // have the right size
  while ((storedChar = getchar()) != '\n' && storedChar != EOF) {
    inputString[stringLength++] = storedChar;
    
    // Runs if at the end of allocated memory
    if (stringLength == stringSize){
      stringSize *= 2;
      char *temp = realloc(inputString, stringSize * sizeof(char));

      // Runs if failed reallocation
      if (temp == NULL){
        printf("Invalid String! Unsuccessful Insert\n");
        free(inputString);
        return;
      }
      inputString = temp;
    }
  }
  
  // Adds Null-terminate to end of string
  inputString[stringLength] = '\0';

  // Validates input ensuring proper sentence
  if (isupper(inputString[0]) &&
     (inputString[stringLength - 1] == '.' ||
      inputString[stringLength - 1] == '?' ||
      inputString[stringLength - 1] == '!')
  ){
    // Deallocates current, allocates new and
    // places into the array
    free(messageArray[selectedIndex]);
    messageArray[selectedIndex] = inputString;

    // Returns successful insert
    return;
  }

  else{
    // Outputs error message frees newly allocated
    // data then returns unsucsessful
    printf("Invalid String! Unsuccessful Insert\n");
    free(inputString);
    return;
  }
}

void count(char* array[], int index) {

  /* Take the string in the form of a character array 

  dynamically aloocate space for this string

  send the string into an if statement 

  */

  int selectedIndex = index;

  // Checks if invalid index has been input
  if (selectedIndex < 0 || selectedIndex > 9){
    // Outputs error message then returns as unsuccessful
    printf("Invalid Index! Unsuccessful Insert\n");
    return;
  }

  char* str = array[selectedIndex];

  int punctuation = 0;
  int digit = 0;
  int letter = 0;
  int special = 0;
  int total = 0;

  for (int i = 0; i < strlen(str); i++){
    if (str[i] == '!' || 
      str[i] == '?' || 
      str[i] == '.'  || 
      str[i] == ',' || 
      str[i] == '"' ||
      str[i] == ':' ||
      str[i] == ';' ||
      str[i] == '-' ||
      str[i] == '_' ||
      str[i] == ')' ||
      str[i] == '(' ||
      str[i] == '{' ||
      str[i] == '}' ||
      str[i] == '[' ||
      str[i] == ']'){
      punctuation += 1;
    }

    else if (str[i] == '0' ||
      str[i] == '1' ||
      str[i] == '2' ||
      str[i] == '3' ||
      str[i] == '4' ||
      str[i] == '5' ||
      str[i] == '6' ||
      str[i] == '7' ||
      str[i] == '8' ||
      str[i] == '9'){
      digit += 1;
    }

    else if (isalpha(str[i])){
      letter += 1;
    }

    else{
      special += 1; 
    }

    total += 1;

  }

  // print the number of punctuation, digits, letters, and special characters
  printf("There are a total of %i",  total);
  printf(" characters in the text \n");
  printf("There are %i", letter);
  printf(" letters. \n");
  printf("There are %i", digit); 
  printf(" digits. \n");
  printf("There are %i", special); 
  printf(" special characters. \n");
  printf("There are %i", punctuation);
  printf(" punctuation characters. \n");
}

void display(char* storedStrings[]) {
  for (int i = 0; i < 10; i++) {
    printf("Message [%d", i);
    printf("]: ");
    printf("%s\n", storedStrings[i]);
  }
}

void freeArray(char* storedMessages[]){
  // Deallocating each data block
  for(int i = 0; i < 10; i++) {
    free(storedMessages[i]);
  }
}

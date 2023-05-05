/***********************************************************
 ** File:    Bar.cpp
 ** Project: CMSC 202 - Project 5
 ** Author:  Connor Silbiger
 ** Date     4/28/2023
 ** Section: N/A
 ** This file contains the cpp file of the Bar class
 **********************************************************/

#include "Bar.h"

Bar::Bar(){
  // Assigns default filename.
  m_fileName = "test.txt";
  m_data = new LL<string>();
}

Bar::Bar(string filename){
  // Assigns filename.
  m_fileName = filename;
  m_data = new LL<string>();
}

Bar::~Bar(){
  // Delete m_data which then calls its destructor.
  delete m_data;
}

void Bar::Start(){
  // Loads file in.
  LoadFile();

  // Gives user choice to remove common words or data
  // with frequency one.
  RemoveCommon();
  RemoveSingles();

  // Sorts data using multimap.
  SortData();

  // Displays info and asks user if they would like
  // to export it.
  DisplayBars();

  // Outputs completed data table.
  Export();
}

void Bar::LoadFile(){
  string wholeLine; // Entire line being read in
  int numImported = 0; // Amount of data imported.
  
  //Declares and opens file
  ifstream inputStream;
  inputStream.open(m_fileName);

  if (inputStream.is_open()) {
    //Keeps reading entire line as long as there is another line
    while(getline(inputStream, wholeLine)){
      // Takes whole line and splits by space
      stringstream Seperate(wholeLine);
      while (getline(Seperate, wholeLine, ' ')) {
        // Removes puncuation and inserts data
        RemovePunct(wholeLine);
        m_data->Insert(wholeLine);

        // Increments Number imported
        numImported += 1;
      }
    }
    // User displayed info about number of data loaded
    cout << numImported << " pieces of data loaded" << endl;
  }
}

void Bar::RemovePunct(string& givenString){
  // Iterates through the string
  for (unsigned int i = 0; i < givenString.size(); i++){
    // Converts character to lower case.
    givenString[i] = tolower(givenString[i]);

    // Runs if character is at beginning and is punctuation.
    if (i == 0 and ispunct(givenString[i])){
      // Removes character.
      givenString.erase(givenString.begin());
      
      // i subtracted to account for array change.
      i -= 1;
    }

    // Runs if character is at end and is punctuation.
    if (i == givenString.size() - 1 and ispunct(givenString[i])){
      // Removes character.
      givenString.erase(givenString.begin() + i);
    }
  }
}

void Bar::RemoveCommon(){
  // Necessary variables are defined.
  string usersChoice; // Check for if user want to consider common words or not.
  Node<string> *foundNode; // Current node being accessed.
  int numDeleted = 0; // Number of data removed.

  do{
    // Asks User if they want to remove common words.
    cout << "Would you like to remove all common words (Only use with essays)?" << endl;
    cout << "(y or n)" << endl;

    // Takes in users input
    cin >> usersChoice;
  // Runs while user hasn't selected available option.
  } while (usersChoice != "y" and usersChoice != "n");

  // Runs if user chooses to delete common words.
  if (usersChoice == "y"){
    // Loops through all of the common words
    for (unsigned int i = 0; i < EXCLUDE_LIST.size(); i++){
      // Looks for if common word is in data set.
      foundNode = m_data->Find(EXCLUDE_LIST[i]);

      // Runs if data is in exclude list.
      if (foundNode != nullptr){
        // Removes node and number deleted is incremented.
        m_data->RemoveAt(foundNode->GetData().first);
        numDeleted += 1;
      }
    }
    cout << numDeleted << " pieces of data removed." << endl;
  }
}

void Bar::RemoveSingles(){
  // Necessary variables are defined.
  string usersChoice; // Check for if user want to consider common words or not.
  int numDeleted = 0; // Number of data removed.
  LL<string> searchList = *m_data; // Linked list that can be accessed with [].
  int originalNum = m_data->GetSize(); // Original amount of data.

  do{
    // Asks User if they want to remove words with frequency one.
    cout << "Would you like to remove all words with a frequency of 1?" << endl;
    cout << "(y or n)" << endl;

    // Takes in users input
    cin >> usersChoice;
  // Runs while user hasn't selected available option.
  } while (usersChoice != "y" and usersChoice != "n");

  // Runs if user chooses to delete common words.
  if (usersChoice == "y"){
    // Loops through all items in linked list
    for (int i = 0; i < originalNum; i++){
      // Runs if there is quantity of only one
      if (searchList[i].second <= 1){
        // Removes node and number deleted is incremented.
        m_data->RemoveAt((m_data->Find(searchList[i].first))->GetData().first);
        numDeleted += 1;
      }
    }
    // Number of data removed displayed to user and m_data
    // made the search list.
    cout << numDeleted << " pieces of data removed." << endl;
  }
}

void Bar::SortData(){
  // Necessary variables are defined.
  LL<string> searchList = *m_data; // Linked list that can be accessed with [].
  pair<int, string> newPair; // New pair that will be imported

  // Loops through every item in linked list
  for (int i = 0; i < m_data->GetSize(); i++){
    // Uses node to place item into multimap, that autimatically sorts by key.
    newPair = pair<int, string>(searchList[i].second, searchList[i].first);
    m_dataSorted.insert(newPair);
  }
}

void Bar::DisplayBars(){
  // Iterator for multimap is created.
  multimap<int, string>::reverse_iterator itr;

  // Iterator used to travers through multimap in reverse.
  for (itr = m_dataSorted.rbegin(); itr != m_dataSorted.rend(); ++itr){
    // Outputs data name
    cout << setw(20) << right << itr->second << ":";

    // Output specified bar char based on freqency specified in key
    for (int i = 0; i < itr->first; i++){
      cout << barChar;
    }

    // Ends line and starts new.
    cout << endl;
  }
}

void Bar::Export(){
  // Necessary variables are defined.
  string usersChoice;

  do{
    // Asks what the output file should be called.
    cout << "Begginning Output..."
    cout << "Would you like to file to be called?" << endl;

    // Takes in users input
    cin >> usersChoice;
  // Runs while user hasn't slected empty string.
  } while (usersChoice == "");

  ofstream outfile(usersChoice += ".txt");

  // Iterator for multimap is created.
  multimap<int, string>::reverse_iterator itr;

  // Iterator used to travers through multimap in reverse.
  for (itr = m_dataSorted.rbegin(); itr != m_dataSorted.rend(); ++itr){
    // Outputs data name
    outfile << setw(20) << right << itr->second << ":";

    // Output specified bar char based on freqency specified in key
    for (int i = 0; i < itr->first; i++){
      outfile << barChar;
    }

    // Ends line and starts new.
    outfile << endl;
  }

  // Closes outfile
  outfile.close();

  // Displays to the user that the output was successful.
  cout << "Output successful."
}
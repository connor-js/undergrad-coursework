//Title: Sequencer.h
//Author: Connor Silbiger
//Date: 3/25/2023
//Description: This is part of the Transcription and Translation Project in CMSC 202 @ UMBC

#include "Sequencer.h"
#include "Strand.h"

Sequencer::Sequencer(string fileName){
  m_fileName = fileName;
}

Sequencer::~Sequencer(){
    // Iterates through each DNA in vector and deletes
    for (int i = 0; i < int(m_DNA.size()); i++){
      delete m_DNA.at(i);
    }

    // Iterates through each DNA in vector and deletes
    for (int i = 0; i < int(m_mRNA.size()); i++){
      delete m_mRNA.at(i);
    }
}

void Sequencer::StartSequencing(){
  // DNA is read in and variable are defined
  ReadFile();
  int continueCheck = 0;

  // Program ends if no DNA has been loaded
  if (int(m_DNA.size() == 0)){
    cout << "Error! empty Strand/s. Program Closing" << endl;
  }

  // Program run regularly with DNA.
  else{
    do{
      // Continously call main menu
      continueCheck = MainMenu();
    // Loop runs until the user chooses to quit
    } while (continueCheck != 5);
  }
}

void Sequencer::DisplayStrands(){
  // Loops through DNA vector
  for (int i = 0; i < int(m_DNA.size()); i++){
    // Outputs data about DNA
    cout << "DNA " << i+1 << ": " << m_DNA.at(i)->GetName() << endl;
    cout << *m_DNA.at(i) << endl;
  }

  // Loops through mRNA vector
  if (m_mRNA.size() > 0){
    for (int i = 0; i < int(m_mRNA.size()); i++){
      // Outputs data about mRNA
      cout << "mRNA " << i+1 << ": " << m_mRNA.at(i)->GetName() << endl;
      cout << *m_mRNA.at(i) << endl;
    }
  }
}

void Sequencer::ReadFile(){
  string wholeLine; // Entire line being read in
  bool newStrand; // Check if strand is new
  Strand* importStrand; // Linked list holding sequence
  
  //Declares and opens file
  ifstream inputStream;
  inputStream.open(m_fileName);

  if (inputStream.is_open()) {
    //Keeps reading entire line as long as there is another line
    while(getline(inputStream, wholeLine)){
      // Updates bool to say new strand is being made
      newStrand = true;

      // Takes whole line and splits by comma's
      stringstream Seperate(wholeLine);
      while (getline(Seperate, wholeLine, ',')) {
        // Checks if it is a new strand
        if (newStrand == true){
          // Creates new strand and updates bool say not new trand
          importStrand = new Strand(wholeLine);
          newStrand = false;
        }

        else{
          // Inserts data into the linked list forming DNA
          importStrand->InsertEnd(wholeLine[0]);
        }
      }
      // Newly imported DNA strand is added to vector
      m_DNA.push_back(importStrand);
    }

    // User displayed info about number of strands loaded
    cout << m_DNA.size() << " strands loaded" << endl;
  }
}

int Sequencer::MainMenu(){
  int usersChoice; // Users selection at main menu

  do{
    // Outputs options available to the user
    cout << "What would you like to do?:" << endl;
    cout << "1. Display Strands" << endl;
    cout << "2. Reverse Strand" << endl;
    cout << "3. Transcribe DNA to mRNA" << endl;
    cout << "4. Translate mRNA to Amino Acids" << endl;
    cout << "5. Exit" << endl;
  
    // User inputs what they would like to do
    cin >> usersChoice;
  // Runs until user selects available option
  } while (usersChoice < 1 or usersChoice > 5);

  switch (usersChoice){
    case 1:
      // Displays all strands to the user
      DisplayStrands();
      break;

    case 2:
      // Lets user select any strand to be reversed
      ReverseSequence();
      break;

    case 3:
      // Creates copies DNA and converts to mRNA strand
      Transcribe();
      break;

    case 4:
      // Lets user select an mRNA strand to convert into amino acid
      Translate();
      break;

    case 5:
      // Ends the program
      return 5;
  } 
  return 1;
}

int Sequencer::ChooseDNA(){
  int usersChoice; // Selected DNA strand

  do{
    // User asked which DNA they want to choose.
    cout << "Choose " << 1 << "-" << m_DNA.size() << endl;
    
    // Users input taken then subtracted by 1 to work with vector
    cin >> usersChoice;
    usersChoice -= 1;
  // Runs until user selects strand of DNA in vector
  }while (usersChoice < 0 or usersChoice > int(m_DNA.size()) - 1);

  // Returns selected DNA strand
  return usersChoice;
}

int Sequencer::ChooseMRNA(){
  int usersChoice; // Selected mRNA strand

  do{
    // User asked which mRNA they want to choose.
    cout << "Choose " << 1 << "-" << m_mRNA.size() << endl;
    
    // Users input taken then subtracted by 1 to work with vector
    cin >> usersChoice;
    usersChoice -= 1;
  // Runs until user selects strand of mRNA in vector
  }while (usersChoice < 0 or usersChoice > int(m_mRNA.size()) - 1);

  // Returns selected mRNA strand
  return usersChoice;
}

void Sequencer::ReverseSequence(){
  int typeChoice; // Choice of type of strand to reverse
  int strandChoice; // Strand index selected

  do{
    // User is asked to select type of sequence to reverse
    cout << "Which type of strand to reverse" << endl;
    cout << "1. DNA" << endl;
    cout << "2. mRNA" << endl;

    // Users selection is input
    cin >> typeChoice;
  // Runs until choice of DNA or mRNA is made
  } while (typeChoice != 1 and typeChoice != 2);

  // Runs if DNA strand is selected to be reversed
  if (typeChoice == 1){
    // User pick DNA to be reversed, which is then reversed.
    strandChoice = ChooseDNA();
    m_DNA.at(strandChoice)->ReverseSequence();
    cout << "Sucess. DNA " << strandChoice+1 << "'s' strand reversed." << endl;
  }

  // Runs if mRNA strand is selected to be reversed
  if (typeChoice == 2){
    // Runs if user has no mRNA to transcribe
    if (m_mRNA.size() == 0){
      // Tells user can't transcribe as there is no mRNA
      cout << "No mRNA to reverse; transcribe first" << endl;
    }

    // Runs if user has mRNA to transcribe
    else{
      // User picks mRNA to be reversed, which is then reversed.
      strandChoice = ChooseMRNA();
      m_mRNA.at(strandChoice)->ReverseSequence();
      cout << "Sucess. mRNA " << strandChoice << "'s' strand reversed" << endl;
    }
  }
}

void Sequencer::Transcribe(){
  Strand* transcribedMRNA; // mRNA strand being created
  
  // Loop iterates through each DNA strand
  for (int i = 0; i < int(m_DNA.size()); i++){
    // mRNA strand is defined
    transcribedMRNA = new Strand(m_DNA.at(i)->GetName());

    // Loop iterates through each neuculetoid of DNA strand
    for (int j = 0; j < m_DNA.at(i)->GetSize() + 1; j++){
      // Checks if Neucluetoud equal to A type
      if (m_DNA.at(i)->GetData(j) == 'A'){
        // Adds corresponding nuculeutoid for mRNA
        transcribedMRNA->InsertEnd('U');
      }

      // Checks if Neucluetoud equal to T type
      if (m_DNA.at(i)->GetData(j) == 'T'){
        // Adds corresponding nuculeutoid for mRNA
        transcribedMRNA->InsertEnd('A');
      }

      // Checks if Neucluetoud equal to C type
      if (m_DNA.at(i)->GetData(j) == 'C'){
        // Adds corresponding nuculeutoid for mRNA
        transcribedMRNA->InsertEnd('G');
      }

      // Checks if Neucluetoud equal to G type
      if (m_DNA.at(i)->GetData(j) == 'G'){
        // Adds corresponding nuculeutoid for mRNA
        transcribedMRNA->InsertEnd('C');
      }
    }

    // Adds mRNA to vector
    m_mRNA.push_back(transcribedMRNA);
  }
  // Displays info about DNA strand converted to mRNA strands
  cout << m_DNA.size() << " DNA strands transcribed to mRNA strands" << endl;
}

void Sequencer::Translate(){
  int usersChoice; // mRNA user chooses to translate
  string aminoAcid; // Formed Amino acid
  string threePair = ""; // Grouped together nucleotides
  int combineCount = 0; // Keeps track of how many nucleotides combined 

  if (m_mRNA.size() == 0){
    cout << "Error! no mRNA strands to translate" << endl;
  }

  else{
    do{
      // User asked to input choice for mRNA to be translated
      cout << "What strand would you like to translate?" << endl;
      cout << "Choose 1-" << m_mRNA.size() << endl;
  
      // Strand choice is input and subtracted by one to account for array
      cin >> usersChoice;
      usersChoice -= 1;
    // Runs until user inputs an existing strand
    } while (usersChoice < 0 or usersChoice > int(m_mRNA.size()) - 1);
  
    // Displays name of Strand being translated to the user
    cout << "***" <<  m_mRNA.at(usersChoice)->GetName() << "***" << endl;
    
    // Loop iterates through each neuculetoid of mRNA strand
    for (int i = 0; i < m_mRNA.at(usersChoice)->GetSize() + 1; i++){
      // Adds nucleotoids together and increments count for number combined  
      threePair = threePair + m_mRNA.at(usersChoice)->GetData(i);
      combineCount += 1;
      
      // Runs if three nucleotides have been combined
      if (combineCount == 3){
        // Converts to Amino acid form and displays
        aminoAcid = Convert(threePair);
        cout << threePair << "->" << aminoAcid << endl;
  
        // Resets counter and combined charachters
        threePair = "";
        combineCount = 0;
      }
    }
  }
}

string Sequencer::Convert(const string trinucleotide){
  if((trinucleotide=="AUU")||(trinucleotide=="AUC")||(trinucleotide=="AUA"))
    return ("Isoleucine");
  else if((trinucleotide=="CUU")||(trinucleotide=="CUC")||(trinucleotide=="CUA")||
	  (trinucleotide=="CUG")|| (trinucleotide=="UUA")||(trinucleotide=="UUG"))
    return ("Leucine");
  else if((trinucleotide=="GUU")||(trinucleotide=="GUC")||
	  (trinucleotide=="GUA")||(trinucleotide=="GUG"))
    return ("Valine");
  else if((trinucleotide=="UUU")||(trinucleotide=="UUC"))
    return ("Phenylalanine");
  else if((trinucleotide=="AUG"))
    return ("Methionine (START)");
  else if((trinucleotide=="UGU")||(trinucleotide=="UGC"))
    return ("Cysteine");
  else if((trinucleotide=="GCU")||(trinucleotide=="GCC")||
	  (trinucleotide=="GCA")||(trinucleotide=="GCG"))
    return ("Alanine");
  else if((trinucleotide=="GGU")||(trinucleotide=="GGC")||
	  (trinucleotide=="GGA")||(trinucleotide=="GGG"))
    return ("Glycine");
  else if((trinucleotide=="CCU")||(trinucleotide=="CCC")||
	  (trinucleotide=="CCA")||(trinucleotide=="CCG"))
    return ("Proline");
  else if((trinucleotide=="ACU")||(trinucleotide=="ACC")||
	  (trinucleotide=="ACA")||(trinucleotide=="ACG"))
    return ("Threonine");
  else if((trinucleotide=="UCU")||(trinucleotide=="UCC")||
	  (trinucleotide=="UCA")||(trinucleotide=="UCG")||
	  (trinucleotide=="AGU")||(trinucleotide=="AGC"))
    return ("Serine");
  else if((trinucleotide=="UAU")||(trinucleotide=="UAC"))
    return ("Tyrosine");
  else if((trinucleotide=="UGG"))
    return ("Tryptophan");
  else if((trinucleotide=="CAA")||(trinucleotide=="CAG"))
    return ("Glutamine");
  else if((trinucleotide=="AAU")||(trinucleotide=="AAC"))
    return ("Asparagine");
  else if((trinucleotide=="CAU")||(trinucleotide=="CAC"))
    return ("Histidine");
  else if((trinucleotide=="GAA")||(trinucleotide=="GAG"))
    return ("Glutamic acid");
  else if((trinucleotide=="GAU")||(trinucleotide=="GAC"))
    return ("Aspartic acid");
  else if((trinucleotide=="AAA")||(trinucleotide=="AAG"))
    return ("Lysine");
  else if((trinucleotide=="CGU")||(trinucleotide=="CGC")||(trinucleotide=="CGA")||
	  (trinucleotide=="CGG")||(trinucleotide=="AGA")||(trinucleotide=="AGG"))
    return ("Arginine");
  else if((trinucleotide=="UAA")||(trinucleotide=="UAG")||(trinucleotide=="UGA"))
    return ("Stop");
  else
    cout << "returning unknown" << endl;
  return ("Unknown");
}

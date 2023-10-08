// UMBC - CMSC 341 - Fall 2023 - Proj0
#include "bingo.h"
Bingo::Bingo(){
    // Default constructor creates empty object.
    m_numRows = 0;
    m_numCols = 0;
    m_minBallVal = 0;
    m_maxBallVal = 0;
    m_helperSize = 0;
    m_card = nullptr;
    m_helper = nullptr;
    m_trackCols = nullptr;
    m_trackRows = nullptr;
}

Bingo::Bingo(int rows, int columns, int min, int max){
    // Checks if any gamebreaking parametres have been used.
    if (columns < 1 || rows < 1 || ((max - min) + 1) % columns != 0 || ((max - min) + 1) < (rows * columns)){ 
        // creates empty object.
        m_numRows = 0;
        m_numCols = 0;
        m_minBallVal = 0;
        m_maxBallVal = 0;
        m_helperSize = 0;
        m_card = nullptr;
        m_helper = nullptr;
        m_trackCols = nullptr;
        m_trackRows = nullptr;
        }

    else{
        // Creates object with the set parameters
        // Essential stats are assigned based of what has been passed through 
        m_numRows = rows;
        m_numCols = columns;
        m_minBallVal = min;
        m_maxBallVal = max;
        m_helperSize = m_maxBallVal + 2;

        // Helper size is determined and then used to create empty list.
        m_helper = new Cell[m_maxBallVal + 2];

        for (int i = 0; i <= m_maxBallVal + 1; i++){
            // Cell is added to helper function and rows made default.
            m_helper[i] = Cell(-1,-1,i);
        }

        // m_card is declared to be a list of rows, the size of m_numRows, where each
        // row points to a list of cells
        m_card = new Cell*[m_numRows];
        // Loop runs for every single row
        for (int i = 0; i < m_numRows; i++){
            // Each row is declared to be a list the size m_numColumns forming column
            m_card[i] = new Cell[m_numCols];
            // Loop runs for every column
            for (int j = 0; j < m_numCols; j++){
                // Each row is then filled with cells forming empty 2D array
                m_card[i][j] = Cell(i,j);

            }
        }

        // m_trackRows list size declared based of number or rows
        m_trackRows = new int[m_numRows];

        // Loop runs for every item in the list
        for (int i = 0; i < m_numRows; i++) {
            // fills list with 0's as board starts with no empty cells.
            m_trackRows[i] = 0;
        }

        // m_trackCols list size declared based of number of cols
        m_trackCols = new int[m_numCols];

        // Loop runs for every item in the list
        for (int i = 0; i < m_numCols; i++) {
            // fills list with 0's as board starts with no empty cells.
            m_trackCols[i] = 0;
        }
    }
}

bool Bingo::reCreateCard(int rows, int columns, int min, int max){
    // Checks if any gamebreaking parametres have been used.
    if (columns < 1 || rows < 1 || ((max - min) + 1) % columns != 0 || ((max - min) + 1) < (rows * columns)){
        // creates empty object.
        m_numRows = 0;
        m_numCols = 0;
        m_minBallVal = 0;
        m_maxBallVal = 0;
        m_helperSize = 0;
        m_card = nullptr;
        m_helper = nullptr;
        m_trackCols = nullptr;
        m_trackRows = nullptr;

        // Returns false as illegal parameteres input
        return false;
    }

    else{
        // Creates object with the set parameters
        // Essential stats are assigned based of what has been passed through 
        m_numRows = rows;
        m_numCols = columns;
        m_minBallVal = min;
        m_maxBallVal = max;
        m_helperSize = m_maxBallVal + 2;

        // Helper size is determined and then used to create empty list.
        m_helper = new Cell[m_maxBallVal + 2];

        for (int i = 0; i <= m_maxBallVal + 1; i++){
            // Cell is added to helper function.
            m_helper[i] = Cell(-1,-1,i);
        }

        // m_card is declared to be a list of rows, the size of m_numRows, where each
        // row points to a list of cells
        m_card = new Cell*[m_numRows];

        // Loop runs for every single row
        for (int i = 0; i < m_numRows; i++){
            // Each row is declared to be a list the size m_numColumns forming column
            m_card[i] = new Cell[m_numCols];

            // Loop runs for every column
            for (int j = 0; j < m_numCols; j++){
                // Each row is then filled with cells forming empty 2D array
                m_card[i][j] = Cell(i,j);
            }
        }

        // m_trackRows list size declared based of number or rows
        m_trackRows = new int[m_numRows];

        // Loop runs for every item in the list
        for (int i = 0; i < m_numRows; i++) {
            // fills list with 0's as board starts with no empty cells.
            m_trackRows[i] = 0;
        }

        // m_trackCols list size declared based of number of cols
        m_trackCols = new int[m_numCols];

        // Loop runs for every item in the list
        for (int i = 0; i < m_numCols; i++) {
            // fills list with 0's as board starts with no empty cells.
            m_trackCols[i] = 0;
        }
    }
    // Returns outcome of initalise card which will be true if numbers
    // on card are successfully created.
    return true;
}

Bingo::~Bingo(){
    // Deallocates the suppporting lists
    delete[] m_trackCols;
    delete[] m_trackRows;
    delete[] m_helper;

    // Deallocates m_card
    // Loop runs for every single row
    for (int i = 0; i < m_numRows; i++){
        // Deallocates each column attached
        delete[] m_card[i];
    }

    // Deallocates remaining empty rows.
    delete[] m_card;

    // Sets pointers to null pointers
    m_card = nullptr;
    m_trackCols = nullptr;
    m_trackRows = nullptr;
    m_helper = nullptr;
}

void Bingo::clear(){
    // Deallocates the suppporting lists
    delete[] m_trackCols;
    delete[] m_trackRows;
    delete[] m_helper;

    // Start deallocating m_card
    // Loop runs for every single row
    for (int i = 0; i < m_numRows; ++i){
        // Deallocates each column attached
        delete[] m_card[i];
    }

    // Deallocates remaining empty rows.
    delete[] m_card;

    // Sets class to default or as empty object
    m_numRows = 0;
    m_numCols = 0;
    m_minBallVal = 0;
    m_maxBallVal = 0;
    m_helperSize = 0;
    m_card = nullptr;
    m_helper = nullptr;
    m_trackCols = nullptr;
    m_trackRows = nullptr;
}

bool Bingo::initCard(){
    // Checks if object is empty
    if (m_card == nullptr and m_helper == nullptr){
        return false;
    }

    // min and max value to be used for each column is declared
    int minValue;
    int maxValue;

    // Loop runs for every column of bingo card
    for (int i = 0; i < m_numCols; i++){
        // Adjusts the min and max values to fit bingo rules for row
        // Runs when working with first column
        if (i == 0){
            // Sets min value to actual min and max to the rows proportion.
            //size = (max-min) / rows
            minValue = m_minBallVal;
            maxValue = m_minBallVal + (((m_maxBallVal - m_minBallVal + 1)/ m_numCols));
        }

        // Runs when working not working with first column
        else{
            // Sets min value to previous max and max to new rows proportion.
            minValue = m_minBallVal + (((m_maxBallVal - m_minBallVal + 1)/ m_numCols) * i);
            maxValue = m_minBallVal + (((m_maxBallVal - m_minBallVal + 1)/ m_numCols) * (i+1));
        }

        // Object then created with range to generate random numbers
        // which is then used to generate list of random ints
        vector<int> shuffledVec;
        Random randShuffle(minValue, maxValue, SHUFFLE);
        int randNum;
        randShuffle.getShuffle(shuffledVec);

        // Loop runs for every row of bingo card
        for (int j = 0; j < m_numRows; j++){
            // Cells are filled for m_card.
            randNum = shuffledVec[j+1];
            m_card[j][i].setVal(randNum);

            // Cells are filled for helper_card
            m_helper[m_card[j][i].getVal()].setVal(m_card[j][i].getVal());
            m_helper[m_card[j][i].getVal()].setCol(m_card[j][i].getCol());
            m_helper[m_card[j][i].getVal()].setRow(m_card[j][i].getRow());
        }
    }
    // Returns true to signal card was succesfully filled with numbers
    return true;
}

vector<int> Bingo::drawBalls(){
    // Random number generating object is created, vector.
    // is declared declared and possible num. of balls is calculated.
    vector<int> shuffledVec;
    Random randShuffle(m_minBallVal, m_maxBallVal, SHUFFLE);
    randShuffle.getShuffle(shuffledVec);

    // Returns the completed list.
    return shuffledVec;
}

int Bingo::play(int numDraws, vector<int> rndBalls){
    // Creates counter for balls until bingo
    int ballCounter = 0;

    // Checks to make sure that number draws is equal to number of balls generated.
    if (numDraws == (m_maxBallVal - m_minBallVal + 1)){
        // Runs loop for every ball in rndBalls
        for (unsigned int i = 0; i < rndBalls.size(); i++){
            // Increments ball counter
            ballCounter += 1;
            
            // Runs for every cell in helper
            for (int j = m_minBallVal; j <= m_maxBallVal; j++){
                // Checks if the ball exists in m_card
                // works because row will not be default value -1.
                if (m_helper[j].getVal() == rndBalls[i] and m_helper[j].getRow() != -1){
                    // Declares and assigns row and col values for easy access.
                    int cellRow = m_helper[j].getRow();
                    int cellCol = m_helper[j].getCol();

                    // Set the cells to empty cell value
                    m_card[cellRow][cellCol].setVal(EMPTYCELL);
                    m_helper[j].setVal(EMPTYCELL);

                    // Increments col and row 
                    m_trackCols[cellCol] += 1;
                    m_trackRows[cellRow] += 1;
                }
            }

            // Peforms check to see if any rows or columns are complete.
            // Runs for every column
            for (int i = 0; i < m_numCols; i++){
                // Checks if column is filled out
                if (m_trackCols[i] == m_numRows){
                    // Return ball count as bingo card is complete
                    return ballCounter;
                }
            }

            // Runs for every row
            for (int i = 0; i < m_numRows; i++){
                // Checks if row is filled out
                if (m_trackRows[i] == m_numCols){
                    // Return ball count as bingo card is complete
                    return ballCounter;
                }
            }
        }
    }
    // Returns -1 if error occurs and card isn't complete.
    return -1;
}

const Bingo & Bingo::operator=(const Bingo & rhs){
    // Self-assignment check
    if (this == &rhs) {
        return *this;
    }

    // Check to see if trying to turn into empty object
    else if (rhs.m_card == nullptr and rhs.m_helper == nullptr){
        return *this;
    }

    // Starts by clearing the current so new can be created
    clear();
    
    // Changes the objects variables to match right hand side
    m_numRows = rhs.m_numRows;
    m_numCols = rhs.m_numCols;
    m_minBallVal = rhs.m_minBallVal;
    m_maxBallVal = rhs.m_maxBallVal;
    m_helperSize = rhs.m_helperSize;

    // Helper size is determined and then used to create empty list.
    m_helper = new Cell[m_maxBallVal + 2];

    for (int i = 0; i <= m_maxBallVal + 1; i++){
        // Cell is added to helper function.
        m_helper[i] = Cell(rhs.m_helper[i].getRow(),rhs.m_helper[i].getCol(),rhs.m_helper[i].getVal());
    }

    // m_card is declared to be a list of rows, the size of m_numRows, where each
    // row points to a list of cells
    m_card = new Cell*[m_numRows];

    // Loop runs for every single row
    for (int i = 0; i < m_numRows; i++){
        // Each row is declared to be a list the size m_numColumns forming column
        m_card[i] = new Cell[m_numCols];

        // Loop runs for every column
        for (int j = 0; j < m_numCols; j++){
            // Each row is then filled with cells forming copied 2D array
            m_card[i][j] = Cell(i,j,rhs.m_card[i][j].getVal());
        }
    }

    // m_trackRows list size declared based of number or rows
    m_trackRows = new int[m_numRows];

    // Loop runs for every item in the list
    for (int i = 0; i < m_numRows; i++) {
        // fills list copied values
        m_trackRows[i] = rhs.m_trackRows[i];
    }

    // m_trackCols list size declared based of number of cols
    m_trackCols = new int[m_numCols];

    // Loop runs for every item in the list
    for (int i = 0; i < m_numCols; i++) {
        // fills list with 0's as board starts with no empty cells.
        m_trackCols[i] = rhs.m_trackCols[i];
    }

    return *this;
}

// The dump function renders the card in the terminal
// This function is provided to facilitate debugging
// Using this function as a test case will not be accepted
void Bingo::dumpCard(){
    cout << "  ";
    cout << "\033[1;35m B   I   N   G   O\033[0m";    
    cout << endl;
    for (int i=1;i <= m_numRows;i++){
        if ((i < 10))
            cout << "\033[1;35m" << "0" << i << " \033[0m";
        else
            cout << "\033[1;35m" << i << " \033[0m";
        for (int j=1;j<= m_numCols;j++){
            if (m_card[i-1][j-1].getVal() == EMPTYCELL)
                cout << "\033[1;31m" << m_card[i-1][j-1].getVal() << "\033[0m" << "  ";
            else
                cout << m_card[i-1][j-1].getVal() << "  ";
        }
        cout << endl;
    }
    cout << endl;
}

// the overloaded equality operator for the Cell object
bool operator==(const Cell & lhs, const Cell & rhs){
    return ((lhs.m_col == rhs.m_col) &&
            (lhs.m_row == rhs.m_row) &&
            (lhs.m_value == rhs.m_value));
}
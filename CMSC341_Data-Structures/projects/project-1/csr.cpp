// CMSC 341 - Fall 2023 - Project 1
#include "csr.h"

///////////////CSR Class Implementation///////////////
// Name: CSR (constructor)
// Desc: default constructor initiallises values
// Preconditions: Default object is created
// Postconditions: Values are initiallised
CSR::CSR(){
    // Default value are set for all members of class
    m_next = nullptr;  
    m_values = nullptr;
    m_col_index = nullptr;
    m_row_index = nullptr;
    m_nonzeros = 0;
    m_m = 0;
    m_n = 0;
}

// Name: CSR (destuctor)
// Desc: Deallocates memory for the object.
// Preconditions: program finishes or delete is used
// Postconditions: All allocated memory is deallocated
CSR::~CSR(){
    // Deallocates the suppporting lists
    delete[] m_values;
    delete[] m_col_index;
    delete[] m_row_index;

    // Pointers are set to nullptr 
    m_next = nullptr;
    m_values = nullptr;
    m_col_index = nullptr;
    m_row_index = nullptr;
}

// Name: CSR (copy constructor)
// Desc: Deallocates memory for the object.
// Preconditions: constructor is called with object
// Postconditions: Deep copy of the object is created
CSR::CSR(const CSR & rhs){
    // Copies memory address and regular values
    m_next = rhs.m_next;
    m_nonzeros = rhs.m_nonzeros;
    m_m = rhs.m_m;
    m_n = rhs.m_n;

    // Allocates memory for new arrays
    m_values = new int[m_nonzeros];
    m_col_index = new int[m_nonzeros];
    m_row_index = new int[m_m + 1];

    // Makes deep copy for columns and m_values
    for (int i = 0; i < m_nonzeros; ++i) {
        m_values[i] = rhs.m_values[i];
        m_col_index[i] = rhs.m_col_index[i];
    }

    // Makes deep copy for rows
    for (int i = 0; i < m_m + 1; ++i) {
        m_row_index[i] = rhs.m_row_index[i];
    }
}


// Name: Compress
// Desc: Recieves a sparece matrix and compresses it
// Preconditions: Recieves matrix along with data about columns
//                Rows and the size
// Postconditions: Sparce matrix is sucesfully compressed
void CSR::compress(int m, int n, int array[], int arraySize){    
    // Checks if 0 matrix has been input
    if (m == 0 or n == 0){
        // Default value are set for all members of class
        m_next = nullptr;  
        m_values = nullptr;
        m_col_index = nullptr;
        m_row_index = nullptr;
        m_nonzeros = 0;
        m_m = 0;
        m_n = 0;
    }

    // Otherwise runs reguarly
    else{
        // Sets rows and columns to the numbers given
        m_m = m;
        m_n = n;

        // Defines variables that will be used
        int currentColumn = 0;
        int currentRow = 0;
        int previousRow = 0;

        // Calculation to find number of non-zeros values in matrix
        // Iterates through the sparce matrix
        for (int i = 0; i < arraySize; i++){
            // Checks if value is non-zero
            if (array[i] != 0){
                // Increments the number of non-zero values
                m_nonzeros += 1;
            }
        }

        // Defines non-zero list, column list and row list
        m_values = new int[m_nonzeros];
        m_col_index = new int[m_nonzeros];
        m_row_index = new int[m_m + 1];

        // Increments through every possible row
        for (int i = 0; i <= m_m; i++){
            // Sets the row equal to 0
            m_row_index[i] = 0;
        }

        // Resets the nonzero list to non zero
        m_nonzeros = 0;

        // Fills out the newly allocated lists
        // Iterates through the sparce matrix
        for (int i = 0; i < arraySize; i++){
            // Checks if value is non-zero
            if (array[i] != 0){
                // Calculates current column and row
                currentColumn = (i+1) % m_n;
                currentRow = ((i+1) / m_n) + 1; // add 1 as first row always 0

                // Checks if current column calculation had no remainder
                if (currentColumn == 0){
                    // Makes it the last column
                    currentColumn = m_n;
                }

                // Checks if current row is last value of row
                if ((i+1) % m_n == 0){
                    // Does not add an extra row as already their
                    currentRow -= 1;
                }

                // Adjusts lists to account new number
                m_values[m_nonzeros] = (array[i]);
                m_col_index[m_nonzeros] = (currentColumn-1);
                m_row_index[currentRow] = m_nonzeros + 1;

                // Iterates non zero counter
                m_nonzeros += 1;
            }
        }

        // Loops through row index
        for (int i = 0; i <= m_m; i++){
            // Checks if at point where empty row has occured but
            // matrix is not empty up to that point.
            if (m_row_index[i] == 0 and previousRow != 0){
                // Accounts for this by making point last filled point
                m_row_index[i] = previousRow;
            }
            
            // Makes sure not setting previous row to zero, i.e could
            // have double zero column in middle of matrix
            if (m_row_index[i] != 0){
                previousRow = m_row_index[i];
            }
        }
    }
}

// Name: Clear
// Desc: Deallocates memory for object
// Preconditions: Object is filled and not default
// Postconditions: Sparce matrix is sucesfully deallocated
void CSR::clear(){
    // Deallocates the suppporting lists
    delete[] m_values;
    delete[] m_col_index;
    delete[] m_row_index;

    // Pointers are set to nullptr 
    m_next = nullptr;
    m_values = nullptr;
    m_col_index = nullptr;
    m_row_index = nullptr;
}

// Name: Empty
// Desc: Checks if an CSR object is empty
// Preconditions: Object exists
// Postconditions: Returns whether object is default
//                 or not signaled by a bool
bool CSR::empty() const{
    // Checks values are equal to the default
    if (
        m_next == nullptr
        && m_values == nullptr
        && m_col_index == nullptr
        && m_row_index == nullptr
        && m_nonzeros == 0
        && m_m == 0
        && m_n == 0
    ){return true;}

    // Returns false as values are not the same
    else{return false;}
}

// Name: GetAt
// Desc: Gets the value in matrix from specific column and row 
//       (assumes counting like index, ie starting from 0)
// Preconditions: Object exists and is not default
// Postconditions: Returns the value at spot or error signalled
//                 by negative number if out of bounds
int CSR::getAt(int row, int  col) const{
    try{
        // Checks if input is out of bounds
        if (row > m_m or row < 0 or col > m_n or col < 0){
            // Throws error if this is the case
            throw std::runtime_error("Attempt to acess point out of bounds");
        }

        // Defines necessary variables that will bea used
        int rowStart = m_row_index[row];
        int rowEnd = m_row_index[row + 1];
        
        // Runs through all possible values of non zeros list by index
        for (int i = rowStart; i <= rowEnd + 1; i++){
            // checks of the columns index is equal to given column
            if (m_col_index[i] == col){
                return m_values[i];
            }
        }

        // Returns 0 as point exists but there is no defined number
        return 0;
    }
    catch(const std::runtime_error& e) {
        // Returns -1 to signal invalid input was given
        return -1;
    }
}

// Name: operator==
// Desc: Overload == operator for the object so you can check if
//       two objects are the same
// Preconditions: Objects exist
// Postconditions: Returns true if objects are same and false if not
bool CSR::operator==(const CSR & rhs) const{
    // Checks if the two objects have same values
    if(
        m_next == rhs.m_next
        &&m_nonzeros == rhs.m_nonzeros
        && m_m == rhs.m_m
        && m_n == rhs.m_n
        && comparePtrArrays(rhs.m_values, m_nonzeros, m_values, m_nonzeros)
        && comparePtrArrays(rhs.m_col_index, m_nonzeros, m_col_index, m_nonzeros)
        && comparePtrArrays(rhs.m_row_index, m_m, m_row_index, m_m)
    ){return true;}

    else{return false;}
}

// Name: sparceRation
// Desc: Calculates the sparce ratio of a matrix
// Preconditions: Objects exist and is not default
// Postconditions: Returns the correct calculation for sparce ratio
int CSR::sparseRatio(){
    // Defines variables and peforms calculations to find sparce ratio
    float numOfValues = m_m * m_n;
    float numOfZeros = numOfValues - m_nonzeros;
    float sparseRatio = (numOfZeros / numOfValues) * 100;

    // Returns completed calculation
    return sparseRatio;
}

// Name: Dump
// Desc: Outputs important values for compressed sparce matrix
// Preconditions: Objects exists
// Postconditions: Correctly outputs the object
void CSR::dump(){
    for (int i=0;i<m_nonzeros;i++)
        cout << m_values[i] << " ";
    cout << endl;
    for (int i=0;i<m_nonzeros;i++)
        cout << m_col_index[i] << " ";
    cout << endl;
    for (int i=0;i<m_m+1;i++)
        cout << m_row_index[i] << " ";
}

//////////////CSRList Class Implementation///////////////
// Name: CSRList
// Desc: Default constructor for the CSR LL
// Preconditions: None
// Postconditions: Correctly initiallises default values
CSRList::CSRList(){
    // Default values are set
    m_head = nullptr;
    m_size = 0;
}

// Name: CSRList
// Desc: Copy constructor for the CSR LL
// Preconditions: constructor run with another CSRList object
// Postconditions: Correctly creates deep copy of LL
CSRList::CSRList(const CSRList & rhs){
    // Initiallises Values
    m_head = nullptr;
    m_size = rhs.m_size;

    // Runs if rhs is not a default object
    if (rhs.m_head != nullptr){
        // Defines variables that will be used
        CSR* rhsCurrNode = rhs.m_head;
        CSR* CurrNode = nullptr;

        // Copies until reaching last element of rhs
        while (rhsCurrNode != nullptr){
            // Creates and allocates new CSR node
            CSR* newNode = new CSR(*rhsCurrNode);

            // Runs if LL is empty/default
            if (m_head == nullptr){
                // Makes new node m_head, adjusts current node
                m_head = newNode;
                CurrNode = m_head;
            }
            else{
                CurrNode->m_next = newNode;
                CurrNode = CurrNode->m_next;
            }

            // Moves rhs current point to the next.
            rhsCurrNode = rhsCurrNode->m_next;
        }
    }
}

// Name: CSRList
// Desc: Destructor for the CSRlist LL
// Preconditions: Object exists
// Postconditions: Correctly deallocates all memory and sets nullptrs
CSRList::~CSRList(){
    // Runs until at the end of the linked list
    while (m_head != nullptr) {
        // Creates temporary node sets to m_head, 
        // moves m_head to next node the deletes temp.
        CSR* tempNode = m_head;
        m_head = m_head->m_next;
        delete tempNode;
    }
}

// Name: empty
// Desc: Checks if a CSR list is default.empty
// Preconditions: The object exists
// Postconditions: Returns bool which details if empty or nor
bool CSRList::empty() const{
    // Return true if m_head is not null pointer as
    // this means compressed sparce matrix exists.
    if (m_head == nullptr){return true;}

    // Returns false if it is null ptr as that means
    // there is not any.
    else{return false;}
}

// Name: insertAtHead
// Desc: Inserts a a node at head spot of linked list
// Preconditions: Node is passed through to be made the head
// Postconditions: m_head points at node and node m_next points 
//                 to the old m_head
void CSRList::insertAtHead(const CSR & matrix){
    // Sets m_head to the next of new node then makes the
    // new node the m_head
    CSR* newNode = new CSR(matrix);
    newNode->m_next = m_head;
    m_head = newNode;

    // Increments size
    m_size += 1;
}

// Name: clear
// Desc: Deallocates memory for an object
// Preconditions: CSRList object exists
// Postconditions: Objects memory is deallocated and
//                 pointers are set to nullptr
void CSRList::clear(){
    // Runs until at the end of the linked list
    while (m_head != nullptr) {
        // Creates temporary node sets to m_head, 
        // moves m_head to next node the deletes temp.
        CSR* tempNode = m_head;
        m_head = m_head->m_next;
        delete tempNode;
    }
}

// Name: getAt
// Desc: Finds the value at specific matricies row and column
// Preconditions: Filled object and matrix index, row and 
//                column are passed in
// Postconditions: Return the value at points provided
int CSRList::getAt(int CSRIndex, int row, int col) const{
    try{
        // Checks matrix index is out of bounds
        if (CSRIndex < 0 or CSRIndex > (m_size - 1) or m_head == nullptr){
            // Throws error if this is the case
            throw std::runtime_error("Attempt to acess matrix out of bounds");
        }

        // Defines values needed to be used
        CSR* tempNode = m_head;
        int indexCount = 0;

        // Loops though until you are at desired matrix
        while (indexCount != CSRIndex){
            tempNode = tempNode->m_next;
            indexCount += 1;
        }

        // Gets the value at the row and col for matrix
        // or returns negative one if it doesen't exist
        return tempNode->getAt(row, col);
    }
    catch(const std::runtime_error& e) {
        // Returns -2 to signal invalid matrix was given
        return -2;
    }
}

// Name: operator==
// Desc: Checks if two CSRList objects are the same
// Preconditions: Objects exist
// Postconditions: Return bool detailing if they are the same or not
bool CSRList::operator== (const CSRList & rhs) const{
    // Defines Pointers that will be used
    CSR* rhsCurrNode = rhs.m_head;
    CSR* CurrNode = m_head;

    // Checks until reaching last element of rhs
    while (rhsCurrNode != nullptr and CurrNode != nullptr){
        if (comparePtrArrays(rhsCurrNode->m_values, rhsCurrNode->m_nonzeros, CurrNode->m_values, CurrNode->m_nonzeros)
            && comparePtrArrays(rhsCurrNode->m_col_index, rhsCurrNode->m_nonzeros, CurrNode->m_col_index, CurrNode->m_nonzeros)
            && comparePtrArrays(rhsCurrNode->m_row_index, rhsCurrNode->m_m, CurrNode->m_row_index, CurrNode->m_m)
        ){
            CurrNode = CurrNode->m_next;
            rhsCurrNode = rhsCurrNode->m_next;
        }
        else{return false;}
    }

    // Returns true as looped through entire linked list
    // And al values are the same.
    return true; 
}

// Name: operator=
// Desc: Turns one object into a deep copy of another
// Preconditions: Objects exist and object being copied isn't default
// Postconditions: Succesfully turns object into deep copy of another
const CSRList& CSRList::operator=(const CSRList & rhs){
    // Runs if rhs is not a default object
    if (rhs.m_head != nullptr){
        // Starts by deallocating memmory
        this->clear();

        // Sets the correct size
        m_size = rhs.m_size;

        // Defines variables that will be used
        CSR* rhsCurrNode = rhs.m_head;
        CSR* CurrNode = nullptr;

        // Copies until reaching last element of rhs
        while (rhsCurrNode != nullptr){
            // Creates and allocates new CSR node
            CSR* newNode = new CSR(*rhsCurrNode);

            // Runs if LL is empty/default
            if (m_head == nullptr){
                // Makes new node m_head, adjusts current node
                m_head = newNode;
                CurrNode = m_head;
            }
            else{
                CurrNode->m_next = newNode;
                CurrNode = CurrNode->m_next;
            }

            // Moves rhs current point to the next.
            rhsCurrNode = rhsCurrNode->m_next;
        }
    }
    return *this;
}

// Name: averageSpareRato
// Desc: Calculate the average sparce ratio for CSRList object
// Preconditions: Object exists and is not empty
// Postconditions: Returns successful calculation
int CSRList::averageSparseRatio(){
    // Returns 0 if linked list is empty
    if (m_head == nullptr){return -1;}

    // Otherwise runs function regularly
    // Temporary node is created and variable defined
    CSR* tempNode = m_head;
    float numOfMatricies = 0;
    float addedSparceRatio = 0;

    // Loops through each node
    while (tempNode != nullptr){
        // Increments varuables
        addedSparceRatio += tempNode->sparseRatio();
        numOfMatricies += 1;

        // Goes to the next node
        tempNode = tempNode->m_next;
    }

    // Returns the calculated average.
    return addedSparceRatio / numOfMatricies;
    
}

// Name: dump
// Desc: Output importand value for CSRList object
// Preconditions: Object exists
// Postconditions: Succesfully outputs all values
void CSRList::dump(){
    if (!empty()){
        CSR* temp = m_head;
        while (temp != nullptr){
            temp->dump();
            temp = temp->m_next;
        }
    }
    else
        cout << "Error: List is empty!" << endl;
}

//////////////Helper Function Implementation///////////////
// Name: dump
// Desc: Helper function that checks if array and array pointer have
//       the same contents
// Preconditions: Two arrays are input one of regular type
//                and one of pointer type
// Postconditions: Returns bool signalling if they are the same or not
bool comparePtrAndRegArrays(const int* arr1, int size1, const int arr2[], int size2) {
    // Checks sizes to make sure they are the same
    if (size1 != size2) {
        return false;
    }
    
    // Iterates through the two arrays
    for (int i = 0; i < size1; ++i) {
        // Checks if they have different values
        if (arr1[i] != arr2[i]) {
            // Returns fail if it has failed
            return false;
        }
    }
    return true;
}

// Name: dump
// Desc: Helper function that checks if two array pointers have
//       the same contents
// Preconditions: Two arrays are input both of pointer type
// Postconditions: Returns bool signalling if they are the same or not
bool comparePtrArrays(const int* arr1, int size1, const int* arr2, int size2) {
    // Checks sizes to make sure they are the same
    if (size1 != size2) {
        return false;
    }
    
    // Iterates through the two arrays
    for (int i = 0; i < size1; ++i) {
        // Checks if they have different values
        if (arr1[i] != arr2[i]) {
            // Returns fail if it has failed
            return false;
        }
    }
    return true;
}
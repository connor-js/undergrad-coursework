#include "csr.h"
#include <iostream>

class Tester {
public:
    // Function: CSR::CSR()
    // Case: Default constructor is run
    // Expected result: Object is created with default values
    bool csrTestDefaultConstructor(){
        CSR defaultObject;
        if (
            defaultObject.m_next == nullptr
            && defaultObject.m_values == nullptr
            && defaultObject.m_col_index == nullptr
            && defaultObject.m_row_index == nullptr
            && defaultObject.m_nonzeros == 0
            && defaultObject.m_m == 0
            && defaultObject.m_n == 0
            ){return true;}

        else{return false;}
    }

    // Function: CSR::CSR(const CSR & rhs)
    // Case: Overloaded constructor creates deep copy of another object of the same time.
    // Expected result: Deep copy of the object is created that has the same values
    bool csrTestOverloadedConstructor(){
        // Defines values passed in to create compressed 
        int testM = 4;
        int testN = 6;
        int testSize = 24;
        int testArray[testSize] = {10, 20, 0, 0, 0, 0,
                                0, 30, 0, 40, 0, 0,
                                0, 0, 50, 60, 70,0,
                                0, 0, 0, 0, 0, 80};

        // Creates compressed sparce matrix
        CSR compressedSparceMatrix;
        compressedSparceMatrix.compress(testM, testN, testArray, testSize);

        // Creates matrix using the overload with object
        CSR DefaultSparceMatrix(compressedSparceMatrix);
        
        // Checks if overload worked checking if values and lists are the same
        if (
            comparePtrAndRegArrays(compressedSparceMatrix.m_values, 8, DefaultSparceMatrix.m_values, 8)
            && comparePtrAndRegArrays(compressedSparceMatrix.m_col_index, 8, DefaultSparceMatrix.m_col_index, 8)
            && comparePtrAndRegArrays(compressedSparceMatrix.m_row_index, 5, DefaultSparceMatrix.m_row_index, 5)
            && compressedSparceMatrix.m_nonzeros == DefaultSparceMatrix.m_nonzeros
            && compressedSparceMatrix.m_m == DefaultSparceMatrix.m_m
            && compressedSparceMatrix.m_n == DefaultSparceMatrix.m_n
            ){return true;}

        else{
            return false;}
    }

    // Function: CSR::compress(int m, int n, int array[], int arraySize)
    // Case: A valid sparce matrix is passed in to be compressed
    // Expected result: Matrix is compressed as expected, without error
    bool csrTestCompressNormalCase(){
        // Defines values passed in to create compressed 
        int testM = 4;
        int testN = 6;
        int testSize = 24;
        int testArray[testSize] = {10, 20, 0, 0, 0, 0,
                                0, 30, 0, 40, 0, 0,
                                0, 0, 50, 60, 70,0,
                                0, 0, 0, 0, 0, 80};

        // Defines the correct outcomes for lists
        int correctNonZeroNumbers[8] = {10, 20, 30, 40, 50, 60, 70, 80};
        int correctColIndex[8] = {0, 1, 1, 3, 2, 3, 4, 5};
        int correctRowIndex[5] = {0, 2, 4, 7, 8};

        // Creates and compresses the sparce matrix
        CSR compressedSparceMatrix;
        compressedSparceMatrix.compress(testM, testN, testArray, testSize);
        
        // Checks if compress works accurately by comparing to what a
        // confirmed correct ouput should look like.
        if (
            comparePtrArrays(compressedSparceMatrix.m_values, 8, correctNonZeroNumbers, 8)
            && comparePtrArrays(compressedSparceMatrix.m_col_index, 8, correctColIndex, 8)
            && comparePtrArrays(compressedSparceMatrix.m_row_index, 5, correctRowIndex, 5)
            && compressedSparceMatrix.m_nonzeros == 8
            && compressedSparceMatrix.m_m == testM
            && compressedSparceMatrix.m_n == testN
            ){return true;}

        else{
            return false;}
    }

    // Function: CSR::compress(int m, int n, int array[], int arraySize)
    // Case: sparce matrix is passed where the user provides 
    //       data which is less than the asking matrix size.
    // Expected result: Matrix is compressed assuming ungiven data is 0s
    bool csrTestCompressSmallMatrixErrorCase(){
        // Defines values passed in to create compressed 
        int testM = 5;
        int testN = 6;
        int testSize = 24;
        int testArray[testSize] = {10, 20, 0, 0, 0, 0,
                                    0, 30, 0, 40, 0, 0,
                                    0, 0, 50, 60, 70,0,
                                    0, 0, 0, 0, 0, 80};

        // Defines the correct outcomes for lists
        int correctNonZeroNumbers[8] = {10, 20, 30, 40, 50, 60, 70, 80};
        int correctColIndex[8] = {0, 1, 1, 3, 2, 3, 4, 5};
        int correctRowIndex[6] = {0, 2, 4, 7, 8, 8};

        // Creates and compresses the sparce matrix
        CSR compressedSparceMatrix;
        compressedSparceMatrix.compress(testM, testN, testArray, testSize);
        
        // Checks if compress works accurately by comparing to what a
        // confirmed correct ouput should look like.
        if (
            comparePtrArrays(compressedSparceMatrix.m_values, 8, correctNonZeroNumbers, 8)
            && comparePtrArrays(compressedSparceMatrix.m_col_index, 8, correctColIndex, 8)
            && comparePtrArrays(compressedSparceMatrix.m_row_index, 5, correctRowIndex, 5)
            && compressedSparceMatrix.m_nonzeros == 8
            && compressedSparceMatrix.m_m == testM
            && compressedSparceMatrix.m_n == testN
            ){return true;}

        else{
            return false;}
    }

    // Function: CSR::compress(int m, int n, int array[], int arraySize)
    // Case: Default constructor is run
    // Expected result: Object is created with default values
    bool csrTestCompressZeroErrorCase(){
        // Defines values passed in to create compressed 
        int testSize = 4;
        int testArray[testSize] = {10, 20, 0,};

        // Creates the object and tries to compress
        CSR compressedSparceMatrix;
        compressedSparceMatrix.compress(0, 0, testArray, testSize);

        // Checks if program has recognised there is a zero and created
        // a default object.
        if (
            compressedSparceMatrix.m_next == nullptr
            && compressedSparceMatrix.m_values == nullptr
            && compressedSparceMatrix.m_col_index == nullptr
            && compressedSparceMatrix.m_row_index == nullptr
            && compressedSparceMatrix.m_nonzeros == 0
            && compressedSparceMatrix.m_m == 0
            && compressedSparceMatrix.m_n == 0
            ){return true;}

        else{return false;}
    }

    // Function: CSR::getAt(int row, int  col) const
    // Case: Given valid row and coordinates in matrix to find
    // Expected result: Outputs the correct value at specific coordinate
    bool csrTestGetAtNormalCase(){
        // Defines values passed in to create compressed 
        int testM = 4;
        int testN = 6;
        int testSize = 24;
        int testArray[testSize] = {10, 20, 0, 0, 0, 0,
                                    0, 30, 0, 40, 0, 0,
                                    0, 0, 50, 60, 70,0,
                                    0, 0, 0, 0, 0, 80};

        // Creates and compresses the sparce matrix
        CSR compressedSparceMatrix;
        compressedSparceMatrix.compress(testM, testN, testArray, testSize);
        int foundValue = compressedSparceMatrix.getAt(2, 3);
        
        // Checks if compress works accurately by comparing to what a
        // confirmed correct ouput should look like.
        if (foundValue == 60){return true;}
        else{return false;}
    }

    // Function: CSR::getAt(int row, int  col) const
    // Case: Given invalid row and coordinates in matrix to find
    // Expected result: Outputs -1 to signal there was an error
    bool csrTestGetAtErrorCase(){
        // Defines values passed in to create compressed 
        int testM = 4;
        int testN = 6;
        int testSize = 24;
        int testArray[testSize] = {10, 20, 0, 0, 0, 0,
                                0, 30, 0, 40, 0, 0,
                                0, 0, 50, 60, 70,0,
                                0, 0, 0, 0, 0, 80};

        // Creates and compresses the sparce matrix
        CSR compressedSparceMatrix;
        compressedSparceMatrix.compress(testM, testN, testArray, testSize);
        int foundValue = compressedSparceMatrix.getAt(10, 15);
        
        // Checks if compress works accurately by comparing to what a
        // confirmed correct ouput should look like.
        if (foundValue == -1){return true;}
        else{return false;}
    }

    // Function: CSR::sparseRatio()
    // Case: Asked to find sparce ratio of a valid matrix
    // Expected result: The correct sparce ratio 75
    bool csrTestSparceRatioNormalCase(){
        // Defines values passed in to create compressed 
        int testM = 4;
        int testN = 6;
        int testSize = 24;
        int testArray[testSize] = {10, 0, 0, 0, 0, 0,
                                0, 30, 0, 40, 0, 0,
                                0, 0, 50, 60, 0, 0,
                                0, 0, 0, 0, 0, 80};

        // Creates and compresses the sparce matrix
        CSR compressedSparceMatrix;
        compressedSparceMatrix.compress(testM, testN, testArray, testSize);
        int sparseRatio = compressedSparceMatrix.sparseRatio();
        
        // Checks if compress works accurately by comparing to what a
        // confirmed correct ouput should look like.
        if (sparseRatio == 75.0){return true;}
        else{
            return false;}
    }

    // Function: CSR::operator==(const CSR & rhs) const
    // Case: Overloaded operator checks if two objects values are the exact same
    // Expected result: Returns True as the two are the same
    bool csrTestOverloadedEqualityOperatorNormalCase(){
        // Defines values passed in to create compressed 
        int testM = 4;
        int testN = 6;
        int testSize = 24;
        int testArray[testSize] = {10, 20, 0, 0, 0, 0,
                                0, 30, 0, 40, 0, 0,
                                0, 0, 50, 60, 70,0,
                                0, 0, 0, 0, 0, 80};

        // Creates compressed sparce matrix
        CSR compressedSparceMatrix;
        compressedSparceMatrix.compress(testM, testN, testArray, testSize);

        // Creates matrix copy
        CSR CopiedMatrix(compressedSparceMatrix);
         
        // Checks if overload worked by checking if values and lists are the same
        if (CopiedMatrix == compressedSparceMatrix){return true;}
        else{return false;}
    }

    // Function: CSR::operator==(const CSR & rhs) const
    // Case: Overloaded operator checks if two default objects are the same
    // Expected result: Still returns true as function works with defaul values.
    bool csrTestOverloadedEqualityOperatorEdgeCase(){
        // Creates two default matricies
        CSR matrixOne;
        CSR matrixTwo;
         
        // Checks if overload worked by checking if values and lists are the same
        if (matrixOne == matrixTwo){return true;}
        else{return false;}
    }

    // Function: bool CSR::empty() const
    // Case: default/empty object is checked to see if it is empty
    // Expected result: Still returns true as function works with defaul values.
    bool csrTestEmptyFunction(){
        // Creates matrix
        CSR matrixOne;

        // Tested if default with function
        if (matrixOne.empty()){return true;}
        else{return false;}

    }

    // Function: CSRList::CSRList()
    // Case: A CSR default object is created.
    // Expected: Default object is created with no problems
    bool csrListTestDefaultConstructor(){
        // Creates matrix
        CSRList matrixList;

        // Returns true if values are default
        if (matrixList.m_head == nullptr && matrixList.m_size == 0){return true;}

        // Returns false if they are not
        else{return false;}
    }

    // Function: CSRList::CSRList(const CSRList & rhs)
    // Case: An Object is created via a copy constructor
    // Expected: An exact deep copy of object passed though is made
    bool csrListTestCopyConstructor(){
        // Generates Matricies and CSR List
        int testOneM = 4;
        int testOneN = 6;
        int testOneSize = 24;
        int testOneArray[testOneSize] = {10, 0, 0, 0, 0, 0,
                                0, 30, 0, 40, 0, 0,
                                0, 0, 50, 60, 0, 0,
                                0, 0, 0, 0, 0, 80};
        int testTwoM = 4;
        int testTwoN = 6;
        int testTwoSize = 24;
        int testTwoArray[testTwoSize] = {10, 0, 76, 0, 0, 0,
                                0, 30, 0, 40, 0, 0,
                                0, 0, 50, 60, 0, 0,
                                0, 21, 0, 0, 0, 80};
        
        // Creates first matrix
        CSR csrOne;
        csrOne.compress(testOneM, testOneN, testOneArray, testOneSize);

        // Creates second matrix
        CSR csrTwo;
        csrTwo.compress(testTwoM, testTwoN, testTwoArray, testTwoSize);

        // Creates LL and adds nodes
        CSRList TestCsrList;
        TestCsrList.insertAtHead(csrOne);
        TestCsrList.insertAtHead(csrTwo);

        // Copy of LL is created
        CSRList copiedList(TestCsrList);

        // Checks if the two are the same
        if(TestCsrList == copiedList){return true;}
        else{return false;}
    }

    // Function: CSRList::empty()
    // Case: A default object is checked to see if its actually default
    // Expected Result: Returns true to signal it is default
    bool csrListTestEmptyFunction(){
        // Creates empty linked list
        CSRList TestCsrList;

        // Returns true if function returns true as this means it has
        // recognised object is empty
        if (TestCsrList.empty() == true){return true;}
        else{return false;}
    }

    // Function: CSRList::insertAtHead(const CSR & matrix)
    // Case: CSR is added to empty CSR list
    // Expected result: Node is added and made the m_head
    bool csrListTestInsertAtHeadEmpty(){
        // Generates Matricies and CSR List
        int testOneM = 4;
        int testOneN = 6;
        int testOneSize = 24;
        int testOneArray[testOneSize] = {10, 0, 0, 0, 0, 0,
                                0, 30, 0, 40, 0, 0,
                                0, 0, 50, 60, 0, 0,
                                0, 0, 0, 0, 0, 80};
        
        // Creates first matrix
        CSR csrOne;
        csrOne.compress(testOneM, testOneN, testOneArray, testOneSize);

        // Creates LL and adds nodes
        CSRList TestCsrList;
        TestCsrList.insertAtHead(csrOne);

        // Checks if succusfully added to linked list and m_head
        // and returns true if this is the case.
        if(TestCsrList.m_head != nullptr){return true;}
        else{return false;}

    }

    // Function: CSRList::insertAtHead(const CSR & matrix)
    // Case: CSR is added to empty CSR list
    // Expected result: Node is added and made the m_head
    bool csrListTestInsertAtHeadFilled(){
        // Generates Matricies and CSR List
        int testOneM = 4;
        int testOneN = 6;
        int testOneSize = 24;
        int testOneArray[testOneSize] = {10, 0, 0, 0, 0, 0,
                                0, 30, 0, 40, 0, 0,
                                0, 0, 50, 60, 0, 0,
                                0, 0, 0, 0, 0, 80};
        int testTwoM = 4;
        int testTwoN = 6;
        int testTwoSize = 24;
        int testTwoArray[testTwoSize] = {10, 0, 76, 0, 0, 0,
                                0, 30, 0, 40, 0, 0,
                                0, 0, 50, 60, 0, 0,
                                0, 21, 0, 0, 0, 80};
        
        // Creates first matrix
        CSR csrOne;
        csrOne.compress(testOneM, testOneN, testOneArray, testOneSize);

        // Creates second matrix
        CSR csrTwo;
        csrTwo.compress(testTwoM, testTwoN, testTwoArray, testTwoSize);

        // Creates LL and adds nodes
        CSRList TestCsrList;
        TestCsrList.insertAtHead(csrOne);
        TestCsrList.insertAtHead(csrTwo);

        // Checks if head is equal to the second CSR and returns true
        // if this is the case as it has been succussfully added
        if(TestCsrList.m_head != nullptr){return true;}
        else{return false;}
    }

    // Function: const CSRList& CSRList::operator=(const CSRList & rhs)
    // Case: Checks if two identical LL are the same
    // Expected result: Returns true because they are same
    bool csrListTestEqualityOperator(){
        // Generates Matricies and CSR List
        int testOneM = 4;
        int testOneN = 6;
        int testOneSize = 24;
        int testOneArray[testOneSize] = {10, 0, 0, 0, 0, 0,
                                0, 30, 0, 40, 0, 0,
                                0, 0, 50, 60, 0, 0,
                                0, 0, 0, 0, 0, 80};
        int testTwoM = 4;
        int testTwoN = 6;
        int testTwoSize = 24;
        int testTwoArray[testTwoSize] = {10, 0, 76, 0, 0, 0,
                                0, 30, 0, 40, 0, 0,
                                0, 0, 50, 60, 0, 0,
                                0, 21, 0, 0, 0, 80};
        
        // Creates first matrix
        CSR csrOne;
        csrOne.compress(testOneM, testOneN, testOneArray, testOneSize);

        // Creates second matrix
        CSR csrTwo;
        csrTwo.compress(testTwoM, testTwoN, testTwoArray, testTwoSize);

        // Creates LL and adds nodes
        CSRList TestCsrList;
        TestCsrList.insertAtHead(csrOne);
        TestCsrList.insertAtHead(csrTwo);

        // Creates LL and adds nodes
        CSRList copiedList;
        copiedList.insertAtHead(csrOne);
        copiedList.insertAtHead(csrTwo);

        // Checks if the two are the same
        if(TestCsrList == copiedList){return true;}
        else{return false;}
    }

    // Function: CSRList::averageSparseRatio()
    // Case: Calculates average sparce ratio where LL has two CSR
    //       with ratios of 75% and 50%
    // Expected result: Calculates the mean of 62.5% that end s up
    //                  as 62% because int is returned not float
    bool csrListTestAverageSparceRatio(){
        // Generates Matricies and CSR List
        int testOneM = 4;
        int testOneN = 6;
        int testOneSize = 24;
        int testOneArray[testOneSize] = {10, 0, 0, 0, 0, 0,
                                0, 30, 0, 40, 0, 0,
                                0, 0, 50, 60, 0, 0,
                                0, 0, 0, 0, 0, 80};
        int testTwoM = 4;
        int testTwoN = 6;
        int testTwoSize = 24;
        int testTwoArray[testTwoSize] = {10, 0, 76, 0, 11, 0,
                                0, 30, 0, 40, 0, 12,
                                2, 0, 50, 60, 0, 9,
                                0, 21, 0, 0, 0, 80};
        
        // Creates first matrix
        CSR csrOne;
        csrOne.compress(testOneM, testOneN, testOneArray, testOneSize);

        // Creates second matrix
        CSR csrTwo;
        csrTwo.compress(testTwoM, testTwoN, testTwoArray, testTwoSize);

        // Creates LL and adds nodes
        CSRList TestCsrList;
        TestCsrList.insertAtHead(csrOne);
        TestCsrList.insertAtHead(csrTwo);

        // Checks if Program has calculated the 
        // expected average sparce ratio
        if(TestCsrList.averageSparseRatio() == 62){return true;}
        else{return false;}
    }

    // Function: const CSRList& CSRList::operator=(const CSRList & rhs)
    // Case: An deep copy of object is created via an equals operator
    // Expected: An exact deep copy of object passed though is made
    bool csrListTestEqualsOperatorNormalCase(){
        // Generates Matricies and CSR List
        int testOneM = 4;
        int testOneN = 6;
        int testOneSize = 24;
        int testOneArray[testOneSize] = {10, 0, 0, 0, 0, 0,
                                0, 30, 0, 40, 0, 0,
                                0, 0, 50, 60, 0, 0,
                                0, 0, 0, 0, 0, 80};
        int testTwoM = 4;
        int testTwoN = 6;
        int testTwoSize = 24;
        int testTwoArray[testTwoSize] = {10, 0, 76, 0, 0, 0,
                                0, 30, 0, 40, 0, 0,
                                0, 0, 50, 60, 0, 0,
                                0, 21, 0, 0, 0, 80};
        
        // Creates first matrix
        CSR csrOne;
        csrOne.compress(testOneM, testOneN, testOneArray, testOneSize);

        // Creates second matrix
        CSR csrTwo;
        csrTwo.compress(testTwoM, testTwoN, testTwoArray, testTwoSize);

        // Creates LL and adds nodes
        CSRList TestCsrList;
        TestCsrList.insertAtHead(csrOne);
        TestCsrList.insertAtHead(csrTwo);

        // Copy of LL is created
        CSRList copiedList = TestCsrList;

        // Checks if the two are the same
        if(TestCsrList == copiedList){return true;}
        else{return false;}
    }

    // Function: const CSRList& CSRList::operator=(const CSRList & rhs)
    // Case: An deep copy of obbject is created via an equals operator
    //       but the right hand side is a default value
    // Expected: No changes are made
    bool csrListTestEqualsOperatorEdgeCase(){
        // Generates Matricies and CSR List
        int testOneM = 4;
        int testOneN = 6;
        int testOneSize = 24;
        int testOneArray[testOneSize] = {10, 0, 0, 0, 0, 0,
                                0, 30, 0, 40, 0, 0,
                                0, 0, 50, 60, 0, 0,
                                0, 0, 0, 0, 0, 80};
        int testTwoM = 4;
        int testTwoN = 6;
        int testTwoSize = 24;
        int testTwoArray[testTwoSize] = {10, 0, 76, 0, 0, 0,
                                0, 30, 0, 40, 0, 0,
                                0, 0, 50, 60, 0, 0,
                                0, 21, 0, 0, 0, 80};
        
        // Creates first matrix
        CSR csrOne;
        csrOne.compress(testOneM, testOneN, testOneArray, testOneSize);

        // Creates second matrix
        CSR csrTwo;
        csrTwo.compress(testTwoM, testTwoN, testTwoArray, testTwoSize);

        // Creates LL and adds nodes
        CSRList TestCsrList;
        TestCsrList.insertAtHead(csrOne);
        TestCsrList.insertAtHead(csrTwo);

        // Creates Default LL
        CSRList defaultCsrList;

        // Attempts to make filled LL into the empty
        TestCsrList = defaultCsrList;

        // Checks if the two are not the same and change
        // has correctly been ignored
        if(TestCsrList == defaultCsrList){return true;}
        else{return false;}
    }

    // Function: CSRList::getAt(int CSRIndex, int row, int col) const
    // Case: Trying to get value at matrix index 0, column 2, row 2
    //       for a valid CSR list
    // Expected: Returns the value 53
    bool csrListTestGetAtNormalCase(){
        // Generates Matricies and CSR List
        int testOneM = 4;
        int testOneN = 6;
        int testOneSize = 24;
        int testOneArray[testOneSize] = {10, 0, 0, 0, 0, 0,
                                0, 30, 0, 40, 0, 0,
                                0, 0, 50, 60, 0, 0,
                                0, 0, 0, 0, 0, 80};
        int testTwoM = 4;
        int testTwoN = 6;
        int testTwoSize = 24;
        int testTwoArray[testTwoSize] = {10, 0, 76, 0, 0, 0,
                                0, 30, 0, 40, 0, 0,
                                0, 0, 53, 60, 0, 0,
                                0, 21, 0, 0, 0, 80};
        
        // Creates first matrix
        CSR csrOne;
        csrOne.compress(testOneM, testOneN, testOneArray, testOneSize);

        // Creates second matrix
        CSR csrTwo;
        csrTwo.compress(testTwoM, testTwoN, testTwoArray, testTwoSize);

        // Creates LL and adds nodes
        CSRList TestCsrList;
        TestCsrList.insertAtHead(csrOne);
        TestCsrList.insertAtHead(csrTwo);

        // Checks if function has retrieved correct value
        if(TestCsrList.getAt(0, 2, 2) == 53){return true;}
        else{return false;}
    }

    // Function: CSRList::getAt(int CSRIndex, int row, int col) const
    // Case: Trying to get value at matrix index 3, column 2, row 2
    //       despite there only being two matrix
    // Expected: Returns -2 to indicate there was an error
    bool csrListTestGetAtEdgelCase(){
        // Generates Matricies and CSR List
        int testOneM = 4;
        int testOneN = 6;
        int testOneSize = 24;
        int testOneArray[testOneSize] = {10, 0, 0, 0, 0, 0,
                                0, 30, 0, 40, 0, 0,
                                0, 0, 50, 60, 0, 0,
                                0, 0, 0, 0, 0, 80};
        int testTwoM = 4;
        int testTwoN = 6;
        int testTwoSize = 24;
        int testTwoArray[testTwoSize] = {10, 0, 76, 0, 0, 0,
                                0, 30, 0, 40, 0, 0,
                                0, 0, 53, 60, 0, 0,
                                0, 21, 0, 0, 0, 80};
        
        // Creates first matrix
        CSR csrOne;
        csrOne.compress(testOneM, testOneN, testOneArray, testOneSize);

        // Creates second matrix
        CSR csrTwo;
        csrTwo.compress(testTwoM, testTwoN, testTwoArray, testTwoSize);

        // Creates LL and adds nodes
        CSRList TestCsrList;
        TestCsrList.insertAtHead(csrOne);
        TestCsrList.insertAtHead(csrTwo);

        // Checks if the two are the same
        if(TestCsrList.getAt(3, 2, 2) == -2){return true;}
        else{return false;}
    }
};

int main(){
    Tester tester;
    
    if (tester.csrTestDefaultConstructor()){
        cout << "CSR Default constructor test case passed" << endl;}
    else {
        cout << "CSR Default constuctor test case failed" << endl;}
    if (tester.csrTestOverloadedConstructor()){
        cout << "CSR Overloaded constructor test case passed" << endl;}
    else {
        cout << "CSR Overloaded constructor test case failed" << endl;}
    if (tester.csrTestCompressNormalCase()){
        cout << "CSR Compress function normal case test case passed" << endl;}
    else {
        cout << "CSR Compress function normal case test case failed" << endl;}
    if (tester.csrTestCompressSmallMatrixErrorCase()){
        cout << "CSR Compress function small matrix edge error case passed" << endl;}
    else {
        cout << "CSR Compress function small matrix edge error case failed" << endl;}
    if (tester.csrTestCompressZeroErrorCase()){
        cout << "CSR Compress function 0 matrix error case passed" << endl;}
    else {
        cout << "CSR Compress function 0 matrix edge error case failed" << endl;}
    if (tester.csrTestGetAtNormalCase()){
        cout << "CSR TestAt function normal case passed" << endl;}
    else {
        cout << "CSR TestAt function normal case failed" << endl;}
    if (tester.csrTestGetAtErrorCase()){
        cout << "CSR TestAt function error case passed" << endl;}
    else {
        cout << "CSR TestAt function error case failed" << endl;}
    if (tester.csrTestSparceRatioNormalCase()){
        cout << "CSR SparceRatio function normal case passed" << endl;}
    else {
        cout << "CSR SparceRatio function normal case failed" << endl;}
    if (tester.csrTestOverloadedEqualityOperatorNormalCase()){
        cout << "CSR Overloaded equality operater function normal case passed" << endl;}
    else {
        cout << "CSR Overloaded equality operater function normal case failed" << endl;}
    if (tester.csrTestOverloadedEqualityOperatorEdgeCase()){
        cout << "CSR Overloaded equality operater function edge case passed" << endl;}
    else {
        cout << "CSR Overloaded equality operater function edge case failed" << endl;}
    if (tester.csrTestEmptyFunction()){
        cout << "CSR Empty function test case passed" << endl;}
    else {
        cout << "CSR Empty function test case failed" << endl;}
    if(tester.csrListTestDefaultConstructor()){
        cout << "CSR list default constructor test passed" << endl;}
    else{
        cout << "CSR list default constructor test failed" << endl;}
    if(tester.csrListTestCopyConstructor()){
        cout << "CSR list copy constructor test passed" << endl;}
    else{
        cout << "CSR list copy constructor test failed" << endl;}
    if(tester.csrListTestEmptyFunction()){
        cout << "CSR list empty function test passed" << endl;}
    else{
        cout << "CSR list empty function test failed" << endl;}
    if(tester.csrListTestInsertAtHeadEmpty()){
        cout << "CSR list insert to empty list test passed" << endl;}
    else{
        cout << "CSR list insert to empty list test failed" << endl;}
    if(tester.csrListTestInsertAtHeadFilled()){
        cout << "CSR list insert to filled list test passed" << endl;}
    else{
        cout << "CSR list insert to filled list test failed" << endl;}
    if(tester.csrListTestEqualityOperator()){
        cout << "CSR list equality operator test passed" << endl;}
    else{
        cout << "CSR list equality operator test failed" << endl;}
    if(tester.csrListTestAverageSparceRatio()){
        cout << "CSR list average sparce ratio test passed" << endl;}
    else{
        cout << "CSR list average sparce ratio test failed" << endl;}
    if(tester.csrListTestEqualsOperatorNormalCase()){
        cout << "CSR list overloaded equals operator normal case test passed" << endl;}
    else{
        cout << "CSR list overloaded equals operator normal case test failed" << endl;}
    if(tester.csrListTestEqualsOperatorEdgeCase()){
        cout << "CSR list overloaded equals operator edge case test passed" << endl;}
    else{
        cout << "CSR list overloaded equals operator edge case test failed" << endl;}
    if(tester.csrListTestGetAtNormalCase()){
        cout << "CSR list get at function normal case test passed" << endl;}
    else{
        cout << "CSR list get at function normal case test failed" << endl;}
    if(tester.csrListTestGetAtEdgelCase()){
        cout << "CSR list get at function edge case test passed" << endl;}
    else{
        cout << "CSR list get at function edge case test failed" << endl;}

    return 0;
}


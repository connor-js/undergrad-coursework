#include <string>
#include <iostream>
using namespace std;

void ab_matrix_multiplication(int rows[4], int column[4]) {
    int matrix[4];
    
    // Creates the matrix
    for (int i=0; i<4; i++) {
        matrix[i] = rows[i] * column[i];
    }

    // Outputs the matrix
    for (int i=0; i < 4; i++){
        cout << matrix[i] << " " << endl;
    }
    
    cout << "\n" << endl;

    return;
}

void ba_matrix_multiplication(int column[4], int rows[4]) {
    int matrix[4][4];

    // Creates the matrix
    for (int i=0; i<4; i++) {
        for (int j=0; j<4; j++) {
            matrix[i][j] = column[i] * rows[j];
        }
    }

    // Outputs the matrix
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            cout << matrix[i][j] << "\n";
        }
    }

    return;
}

int main(){
    // Creates the rows and columns
    int a[4] = {1, 2, 3, 4};
    int b[4] = {5, 6, 7, 8};

    ab_matrix_multiplication(a, b);
    ba_matrix_multiplication(b, a);
}
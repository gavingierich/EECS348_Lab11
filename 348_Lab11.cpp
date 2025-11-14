/*
* Gavin Gierich
* 11/13/2025
* Lab 11 - Matrix Class
* This program defines a Matrix class to perform various operations on square matrices,
* including addition, multiplication, diagonal sum, row/column swapping, and element updating.
*/


#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
using namespace std;

// Class to represent a square matrix
class Matrix {
// Private members
private:
	// 2D vector to store matrix data
    std::vector<std::vector<int>> data;

	// Size of the matrix
    int n;

// Public members
public:
	// Construct a square matrix of size n x n
	Matrix(int size) : n(size), data(size, std::vector<int>(size, 0)) {}

	// Function to read matrix data from a file
    void readMatrix(ifstream& fin) {
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                fin >> data[i][j];
            }
        }
    }

	// Function to print the matrix
    void print() const {
        for (const auto& row : data) {
            for (const auto& elem : row) {
                cout << setw(4) << elem;
            }
            cout << endl;
        }
	}

	// Overload + operator for matrix addition
    Matrix operator+(const Matrix& other) const {
        Matrix result(n);
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                result.data[i][j] = this->data[i][j] + other.data[i][j];
            }
        }
        return result;
	}

	// Overload * operator for matrix multiplication
    Matrix operator*(const Matrix& other) const {
        Matrix result(n);
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                for (int k = 0; k < n; ++k) {
                    result.data[i][j] += this->data[i][k] * other.data[k][j];
                }
            }
        }
        return result;
	}

	// Function to calculate the sum of the main diagonal
    int sumDiagonal() const {
        int sum = 0;
        for (int i = 0; i < n; ++i) {
            sum += data[i][i];
        }
        return sum;
    }

	// Function to swap two rows
    Matrix swapRows(int r1  = 0, int r2 = 1) const {
        Matrix result = *this;
        std::swap(result.data[r1], result.data[r2]);
        return result;
	}

	// Function to swap two columns
    Matrix swapCols(int c1 = 0, int c2 = 1) const {
        Matrix result = *this;
        for (int i = 0; i < n; ++i) {
            std::swap(result.data[i][c1], result.data[i][c2]);
        }
        return result;
    }

	// Function to update a specific element in the matrix
    Matrix update(int r = 0, int c = 0, int val=100) const {
        Matrix result = *this;
        result.data[r][c] = val;
        return result;
	}
};


// Main function
int main() {
	// Prompt user for filename
    string filename;
    cout << "Enter the filename: ";
    cin >> filename;

	// Open the file
    ifstream fin(filename);
    if (!fin.is_open()) {
        cerr << "Error opening file";
        return 1;
    }

	// Read matrix size
    int n;
    fin >> n;

	// Read matrices A and B from the file
    Matrix A(n);
    A.readMatrix(fin);

	Matrix B(n);
	B.readMatrix(fin);

    // Close the file
	fin.close();

	// Print matrices A and B
	A.print();
    B.print();

	// Menu loop
    bool running = true;

    while (running) {
        string choice;
        cout << "\n---------- Menu ----------";
        cout << "\n1) Print Matrices";
        cout << "\n2) Add Matrices";
        cout << "\n3) Multiply Matrices";
        cout << "\n4) Get sum of diagonals";
        cout << "\n5) Swap rows";
        cout << "\n6) Swap columns";
        cout << "\n7) Update Matrix";
        cout << "\n8) Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        cout << "\n";

		// Choice 1 - Print Matrices
        if (choice == "1") {
            cout << "Matrix A:\n"; A.print();
            cout << "\nMatrix B:\n"; B.print();
        }
		// Choice 2 - Add Matrices
        else if (choice == "2") {
            cout << "Added Matrices:\n";
            Matrix C = A + B;
            C.print();
        }
		// Choice 3 - Multiply Matrices
        else if (choice == "3") {
            cout << "Multiplied Matrices:\n";
            Matrix C = A * B;
            C.print();
        }
		// Choice 4 - Sum of Diagonals
        else if (choice == "4") {
            string mat;
            cout << "1) Matrix A\n2) Matrix B\nEnter choice: ";
            cin >> mat;

            if (mat == "1") {
                cout << A.sumDiagonal();
            }
            else if (mat == "2") {
                cout << B.sumDiagonal();
            }
            else cout << "Invalid choice\n";
        }
		// Choice 5 - Swap Rows
        else if (choice == "5") {
            int r1, r2;
            cout << "Enter two row indices to swap(0 1): ";
            cin >> r1 >> r2;

            if (r1 >= n || r2 >= n) {
                cout << "Invalid row indexes";
                continue;
            }

            string mat;
            cout << "1) Matrix A\n2) Matrix B\nEnter choice: ";
            cin >> mat;

            if (mat == "1") {
                A = A.swapRows(r1, r2);
                A.print();
            }
            else if (mat == "2") {
                B = B.swapRows(r1, r2);
                B.print();
            }
            else cout << "Invalid choice\n";
        }
		// Choice 6 - Swap Columns
        else if (choice == "6") {
            int c1, c2;
            cout << "Enter two column indices to swap: ";
            cin >> c1 >> c2;

            if (c1 >= n || c2 >= n) {
                cout << "Invalid column indexes";
                continue;
            }

            string mat;
            cout << "1) Matrix A\n2) Matrix B\nEnter choice: ";
            cin >> mat;

            if (mat == "1") {
                A = A.swapCols(c1, c2);
                A.print();
            }
            else if (mat == "2") {
                B = B.swapCols(c1, c2);
                B.print();
            }
            else cout << "Invalid choice\n";
        }
		// Choice 7 - Update Matrix
        else if (choice == "7") {
            int r, c, val;
            cout << "Enter (row col value): ";

            if (r >= n || c >= n || r < 0 || c < 0) {
                cout << "Invalid row/column indexes\n";
                continue;
			}

            string mat;
            cout << "1) Matrix A\n2) Matrix B\nEnter choice: ";
            cin >> mat;

            if (mat == "1") {
                A = A.update(r, c, val);
                A.print();
            }
            else if (mat == "2") {
                B = B.update(r, c, val);
                B.print();
            }
            else cout << "Invalid choice\n";
        }
		// Choice 8 - Exit
        else if (choice == "8") {
            cout << "\nClosing Program...";
            running = false;
        }
		// Invalid Choice
        else {
            cout << "\nEnter a valid choice";
        }
    }

	// End of program
    return 0;
}







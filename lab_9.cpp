#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <limits>
using namespace std;

bool readMatrices(const string &filename, vector<vector<int>> &A, vector<vector<int>> &B, int &N) {
    ifstream fin(filename);
    if (!fin) {
        cerr << "Error: Unable to open file " << filename << endl;
        return false;
    }
    fin >> N;
    if (N <= 0) {
        cerr << "Error: Invalid matrix size." << endl;
        return false;
    }
    A.assign(N, vector<int>(N));
    B.assign(N, vector<int>(N));

    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            fin >> A[i][j];

    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            fin >> B[i][j];

    fin.close();
    return true;
}

void printMatrix(const vector<vector<int>> &M) {
    for (const auto &row : M) {
        for (int val : row)
            cout << setw(4) << val;
        cout << endl;
    }
    cout << endl;
}

vector<vector<int>> addMatrices(const vector<vector<int>> &A, const vector<vector<int>> &B) {
    int N = A.size();
    vector<vector<int>> C(N, vector<int>(N));
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            C[i][j] = A[i][j] + B[i][j];
    return C;
}

vector<vector<int>> multiplyMatrices(const vector<vector<int>> &A, const vector<vector<int>> &B) {
    int N = A.size();
    vector<vector<int>> C(N, vector<int>(N, 0));
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            for (int k = 0; k < N; ++k)
                C[i][j] += A[i][k] * B[k][j];
    return C;
}

void sumDiagonals(const vector<vector<int>> &M) {
    int N = M.size();
    int mainSum = 0, secondarySum = 0;
    for (int i = 0; i < N; ++i) {
        mainSum += M[i][i];
        secondarySum += M[i][N - 1 - i];
    }
    cout << "Main diagonal sum: " << mainSum << endl;
    cout << "Secondary diagonal sum: " << secondarySum << endl << endl;
}

void swapRows(vector<vector<int>> &M, int r1, int r2) {
    swap(M[r1], M[r2]);
    printMatrix(M);
}

void swapCols(vector<vector<int>> &M, int c1, int c2) {
    int N = M.size();
    for (int i = 0; i < N; ++i)
        swap(M[i][c1], M[i][c2]);
    printMatrix(M);
}

void updateElement(vector<vector<int>> &M, int r, int c, int val) {
    M[r][c] = val;
    printMatrix(M);
}

int getIntInRange(string prompt, int minVal, int maxVal) {
    int val;
    while (true) {
        cout << prompt;
        if (cin >> val && val >= minVal && val <= maxVal)
            break;
        cout << "Invalid input. Try again." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return val;
}

int main() {
    string filename;
    cout << "Enter input file name: ";
    cin >> filename;

    int N;
    vector<vector<int>> A, B;
    if (!readMatrices(filename, A, B, N))
        return 1;

    cout << "Matrix A:" << endl;
    printMatrix(A);
    cout << "Matrix B:" << endl;
    printMatrix(B);

    cout << "Matrix A + B:" << endl;
    printMatrix(addMatrices(A, B));

    cout << "Matrix A x B:" << endl;
    printMatrix(multiplyMatrices(A, B));


    string matrixChoice;
    cout << "Enter a matrix whose diagonals you want summed (A or B): ";
    cin >> matrixChoice;
    while (matrixChoice != "A" && matrixChoice != "B") {
        cout << "Please enter A or B: ";
        cin >> matrixChoice;
    }

    if (matrixChoice == "A")
        sumDiagonals(A);
    else
        sumDiagonals(B);


    cout << "Choose which matrix to swap rows on (A or B): ";
    cin >> matrixChoice;
    while (matrixChoice != "A" && matrixChoice != "B") {
        cout << "Please enter A or B: ";
        cin >> matrixChoice;
    }

    int r1 = getIntInRange("Enter first row index (0 to " + to_string(N - 1) + "): ", 0, N - 1);
    int r2 = getIntInRange("Enter second row index (0 to " + to_string(N - 1) + "): ", 0, N - 1);
    while (r1 == r2) {
        cout << "Rows cannot be the same. Try again." << endl;
        r2 = getIntInRange("Enter a different row index: ", 0, N - 1);
    }

    if (matrixChoice == "A")
        swapRows(A, r1, r2);
    else
        swapRows(B, r1, r2);

    cout << "Choose which matrix to swap columns on (A or B): ";
    cin >> matrixChoice;
    while (matrixChoice != "A" && matrixChoice != "B") {
        cout << "Please enter A or B: ";
        cin >> matrixChoice;
    }

    int c1 = getIntInRange("Enter first column index (0 to " + to_string(N - 1) + "): ", 0, N - 1);
    int c2 = getIntInRange("Enter second column index (0 to " + to_string(N - 1) + "): ", 0, N - 1);
    while (c1 == c2) {
        cout << "Columns cannot be the same. Try again." << endl;
        c2 = getIntInRange("Enter a different column index: ", 0, N - 1);
    }

    if (matrixChoice == "A")
        swapCols(A, c1, c2);
    else
        swapCols(B, c1, c2);

    
    cout << "Choose which matrix to update an entry in (A or B): ";
    cin >> matrixChoice;
    while (matrixChoice != "A" && matrixChoice != "B") {
        cout << "Please enter A or B: ";
        cin >> matrixChoice;
    }

    int r = getIntInRange("Enter row index (0 to " + to_string(N - 1) + "): ", 0, N - 1);
    int c = getIntInRange("Enter column index (0 to " + to_string(N - 1) + "): ", 0, N - 1);
    int val = getIntInRange("Enter new integer value: ", numeric_limits<int>::min(), numeric_limits<int>::max());

    if (matrixChoice == "A")
        updateElement(A, r, c, val);
    else
        updateElement(B, r, c, val);

    cout << "\nFinal Matrices:\nMatrix A:\n";
    printMatrix(A);
    cout << "Matrix B:\n";
    printMatrix(B);

    return 0;
}


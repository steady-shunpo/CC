#include <iostream>
#include <vector>
using namespace std;

bool isSafe(int row, int col, vector<int> &board) {
    for (int i = 0; i < row; i++) {
        int prevCol = board[i];

        // Same column
        if (prevCol == col)
            return false;

        // Diagonal check
        if (abs(prevCol - col) == abs(i - row))
            return false;
    }
    return true;
}

bool solveNQueens(int row, int n, vector<int> &board) {
    if (row == n)
        return true;

    for (int col = 0; col < n; col++) {

        if (isSafe(row, col, board)) {
            board[row] = col;  // place queen

            if (solveNQueens(row + 1, n, board))
                return true;

            board[row] = -1;   // backtrack
        }
    }
    return false;
}

int main() {

    int n;
    cout << "Enter value of N: ";
    cin >> n;

    vector<int> board(n, -1);

    if (solveNQueens(0, n, board)) {

        cout << "\nSolution:\n";

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {

                if (board[i] == j)
                    cout << "Q ";
                else
                    cout << ". ";
            }
            cout << endl;
        }

    } else {
        cout << "No solution exists\n";
    }

    return 0;
}
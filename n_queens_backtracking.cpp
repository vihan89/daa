#include <iostream>
#include <vector>
using namespace std;

int solutionCount = 0;

void printBoard(vector<int>& board, int n) {
    cout << "\nSolution " << solutionCount << ":\n";
    cout << "Queen positions (row, col): ";
    for (int i = 0; i < n; i++) {
        cout << "(" << i << "," << board[i] << ") ";
    }
    cout << endl;
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (board[i] == j)
                cout << "Q ";
            else
                cout << ". ";
        }
        cout << endl;
    }
    cout << endl;
}

bool isSafe(vector<int>& board, int row, int col) {
    // Check if placing queen at (row, col) is safe
    for (int i = 0; i < row; i++) {
        // Check same column
        if (board[i] == col)
            return false;
        
        // Check diagonal
        if (abs(board[i] - col) == abs(i - row))
            return false;
    }
    return true;
}

void solveNQueens(vector<int>& board, int row, int n, bool findAll) {
    if (row == n) {
        // Found a solution
        solutionCount++;
        printBoard(board, n);
        return;
    }
    
    for (int col = 0; col < n; col++) {
        if (isSafe(board, row, col)) {
            board[row] = col; // Place queen
            
            solveNQueens(board, row + 1, n, findAll);
            
            if (!findAll && solutionCount > 0)
                return;
            
            board[row] = -1; // Backtrack
        }
    }
}

int main() {
    int n;
    char choice;
    
    cout << "N-Queens Problem using Backtracking\n";
    cout << "===================================\n";
    cout << "Enter the value of N (board size): ";
    cin >> n;
    
    if (n < 1) {
        cout << "Invalid board size!\n";
        return 1;
    }
    
    if (n == 2 || n == 3) {
        cout << "No solution exists for N = " << n << endl;
        return 0;
    }
    
    cout << "Find all solutions? (y/n): ";
    cin >> choice;
    bool findAll = (choice == 'y' || choice == 'Y');
    
    vector<int> board(n, -1); // board[i] = column where queen is placed in row i
    solutionCount = 0;
    
    cout << "\nSolving " << n << "-Queens Problem...\n";
    cout << "===================================\n";
    
    solveNQueens(board, 0, n, findAll);
    
    if (solutionCount == 0) {
        cout << "No solution found!\n";
    } else {
        cout << "===================================\n";
        cout << "Total solutions found: " << solutionCount << endl;
    }
    
    // Additional info for common board sizes
    if (n == 4) {
        cout << "\nNote: For 4-Queens, there are exactly 2 solutions.\n";
    } else if (n == 8) {
        cout << "\nNote: For 8-Queens, there are 92 solutions.\n";
    }
    
    return 0;
}

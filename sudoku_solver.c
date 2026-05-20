#include <stdio.h>

#define SIZE 9

// Function to print Sudoku board
void printBoard(int board[SIZE][SIZE]) {
    int i, j;

    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Check whether number is present in row
int isRowSafe(int board[SIZE][SIZE], int row, int num) {
    int col;

    for(col = 0; col < SIZE; col++) {
        if(board[row][col] == num)
            return 0;
    }

    return 1;
}

// Check whether number is present in column
int isColSafe(int board[SIZE][SIZE], int col, int num) {
    int row;

    for(row = 0; row < SIZE; row++) {
        if(board[row][col] == num)
            return 0;
    }

    return 1;
}

// Check whether number is present in 3x3 box
int isBoxSafe(int board[SIZE][SIZE], int startRow, int startCol, int num) {
    int row, col;

    for(row = 0; row < 3; row++) {
        for(col = 0; col < 3; col++) {
            if(board[row + startRow][col + startCol] == num)
                return 0;
        }
    }

    return 1;
}

// Check whether placing number is safe
int isSafe(int board[SIZE][SIZE], int row, int col, int num) {

    return isRowSafe(board, row, num) &&
           isColSafe(board, col, num) &&
           isBoxSafe(board, row - row % 3, col - col % 3, num);
}

// Find empty location
int findEmptyLocation(int board[SIZE][SIZE], int *row, int *col) {
    int i, j;

    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {

            if(board[i][j] == 0) {
                *row = i;
                *col = j;
                return 1;
            }
        }
    }

    return 0;
}

// Sudoku Solver using Backtracking
int solveSudoku(int board[SIZE][SIZE]) {

    int row, col, num;

    // If no empty location -> solved
    if(!findEmptyLocation(board, &row, &col))
        return 1;

    // Try numbers 1 to 9
    for(num = 1; num <= 9; num++) {

        // Check whether safe
        if(isSafe(board, row, col, num)) {

            // Place number
            board[row][col] = num;

            // Recursive call
            if(solveSudoku(board))
                return 1;

            // Backtrack
            board[row][col] = 0;
        }
    }

    return 0;
}

int main() {

    int board[SIZE][SIZE] = {

        {3,0,6,5,0,8,4,0,0},
        {5,2,0,0,0,0,0,0,0},
        {0,8,7,0,0,0,0,3,1},
        {0,0,3,0,1,0,0,8,0},
        {9,0,0,8,6,3,0,0,5},
        {0,5,0,0,9,0,6,0,0},
        {1,3,0,0,0,0,2,5,0},
        {0,0,0,0,0,0,0,7,4},
        {0,0,5,2,0,6,3,0,0}

    };

    printf("Original Sudoku:\n\n");
    printBoard(board);

    if(solveSudoku(board)) {

        printf("\nSolved Sudoku:\n\n");
        printBoard(board);

    } else {

        printf("No solution exists");
    }

    return 0;
}

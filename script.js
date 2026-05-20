const grid = document.getElementById("sudoku-grid");

// Create 9x9 grid
for (let row = 0; row < 9; row++) {

    const tr = document.createElement("tr");

    for (let col = 0; col < 9; col++) {

        const td = document.createElement("td");

        const input = document.createElement("input");

        input.type = "number";
        input.min = "1";
        input.max = "9";

        td.appendChild(input);
        tr.appendChild(td);
    }

    grid.appendChild(tr);
}

// Get board values
function getBoard() {

    let board = [];

    for (let row = 0; row < 9; row++) {

        board[row] = [];

        for (let col = 0; col < 9; col++) {

            let value = grid.rows[row].cells[col].firstChild.value;

            board[row][col] = value ? parseInt(value) : 0;
        }
    }

    return board;
}

// Display solved board
function setBoard(board) {

    for (let row = 0; row < 9; row++) {

        for (let col = 0; col < 9; col++) {

            grid.rows[row].cells[col].firstChild.value =
                board[row][col];
        }
    }
}

// Check safe placement
function isSafe(board, row, col, num) {

    // Row check
    for (let x = 0; x < 9; x++) {

        if (board[row][x] === num)
            return false;
    }

    // Column check
    for (let x = 0; x < 9; x++) {

        if (board[x][col] === num)
            return false;
    }

    // 3x3 box check
    let startRow = row - row % 3;
    let startCol = col - col % 3;

    for (let i = 0; i < 3; i++) {

        for (let j = 0; j < 3; j++) {

            if (board[i + startRow][j + startCol] === num)
                return false;
        }
    }

    return true;
}

// Backtracking algorithm
function solve(board) {

    for (let row = 0; row < 9; row++) {

        for (let col = 0; col < 9; col++) {

            if (board[row][col] === 0) {

                for (let num = 1; num <= 9; num++) {

                    if (isSafe(board, row, col, num)) {

                        board[row][col] = num;

                        if (solve(board))
                            return true;

                        // Backtrack
                        board[row][col] = 0;
                    }
                }

                return false;
            }
        }
    }

    return true;
}

// Solve button function
function solveSudoku() {

    let board = getBoard();

    if (solve(board)) {

        setBoard(board);

        alert("Sudoku Solved Successfully!");

    } else {

        alert("No Solution Exists!");
    }
}

// Clear board
function clearGrid() {

    for (let row = 0; row < 9; row++) {

        for (let col = 0; col < 9; col++) {

            grid.rows[row].cells[col].firstChild.value = "";
        }
    }
}

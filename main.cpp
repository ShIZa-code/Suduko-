// Professional Sudoku Solver with Sample Puzzles
// Works like online Sudoku games with pre-filled numbers

#include <windows.h>
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <cstdlib>
#include <ctime>
using namespace std;

// Control IDs
#define ID_BUTTON_SOLVE 2001
#define ID_BUTTON_CLEAR 2002
#define ID_BUTTON_VALIDATE 2003
#define ID_BUTTON_NEW_GAME 2004
#define ID_EDIT_GRID_START 3000

// Global variables
HWND hMainWindow;
HWND hGridCells[9][9];
int sudokuGrid[9][9];
int originalGrid[9][9]; // Track given numbers
int currentPuzzle = 0;

// Sample puzzles (like online Sudoku games)
int samplePuzzles[5][9][9] = {
    // Puzzle 1 - Easy
    {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    },
    // Puzzle 2 - Medium
    {
        {0, 0, 0, 6, 0, 0, 4, 0, 0},
        {7, 0, 0, 0, 0, 3, 6, 0, 0},
        {0, 0, 0, 0, 9, 1, 0, 8, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 5, 0, 1, 8, 0, 0, 0, 3},
        {0, 0, 0, 3, 0, 6, 0, 4, 5},
        {0, 4, 0, 2, 0, 0, 0, 6, 0},
        {9, 0, 3, 0, 0, 0, 0, 0, 0},
        {0, 2, 0, 0, 0, 0, 1, 0, 0}
    },
    // Puzzle 3 - Hard
    {
        {0, 0, 0, 0, 0, 0, 6, 8, 0},
        {0, 0, 0, 0, 0, 3, 0, 0, 0},
        {7, 0, 0, 6, 0, 0, 0, 0, 0},
        {0, 7, 0, 0, 9, 0, 0, 0, 0},
        {5, 0, 0, 0, 0, 7, 0, 0, 0},
        {0, 0, 0, 0, 4, 5, 7, 0, 0},
        {0, 0, 0, 1, 0, 0, 0, 0, 0},
        {0, 8, 0, 0, 0, 9, 0, 0, 0},
        {0, 2, 0, 0, 0, 0, 0, 0, 1}
    },
    // Puzzle 4 - Easy
    {
        {1, 0, 0, 4, 8, 9, 0, 0, 6},
        {7, 3, 0, 0, 0, 0, 0, 4, 0},
        {0, 0, 0, 0, 0, 1, 2, 9, 0},
        {0, 0, 7, 0, 5, 0, 2, 0, 0},
        {0, 0, 1, 0, 0, 0, 8, 0, 0},
        {0, 0, 8, 0, 2, 0, 3, 0, 0},
        {0, 9, 6, 8, 0, 0, 0, 0, 0},
        {0, 2, 0, 0, 0, 0, 0, 1, 4},
        {5, 0, 0, 9, 7, 2, 0, 0, 8}
    },
    // Puzzle 5 - Medium
    {
        {0, 0, 5, 3, 0, 0, 0, 0, 0},
        {8, 0, 0, 0, 0, 0, 0, 2, 0},
        {0, 7, 0, 0, 1, 0, 5, 0, 0},
        {4, 0, 0, 0, 0, 5, 3, 0, 0},
        {0, 1, 0, 0, 7, 0, 0, 0, 6},
        {0, 0, 3, 2, 0, 0, 0, 8, 0},
        {0, 6, 0, 5, 0, 0, 0, 0, 9},
        {0, 0, 4, 0, 0, 0, 0, 3, 0},
        {0, 0, 0, 0, 0, 9, 7, 0, 0}
    }
};

// ==================== SUDOKU SOLVER CLASS ====================
class SudokuSolver {
private:
    int grid[9][9];
    
    // Check if number is valid in position
    bool isValid(int row, int col, int num) {
        // Check row
        for (int x = 0; x < 9; x++) {
            if (grid[row][x] == num) return false;
        }
        
        // Check column
        for (int x = 0; x < 9; x++) {
            if (grid[x][col] == num) return false;
        }
        
        // Check 3x3 box
        int startRow = row - row % 3;
        int startCol = col - col % 3;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (grid[i + startRow][j + startCol] == num) return false;
            }
        }
        
        return true;
    }
    
    // Backtracking solver
    bool solve() {
        for (int row = 0; row < 9; row++) {
            for (int col = 0; col < 9; col++) {
                if (grid[row][col] == 0) {
                    for (int num = 1; num <= 9; num++) {
                        if (isValid(row, col, num)) {
                            grid[row][col] = num;
                            
                            if (solve()) {
                                return true;
                            }
                            
                            grid[row][col] = 0; // Backtrack
                        }
                    }
                    return false;
                }
            }
        }
        return true;
    }
    
public:
    // Load grid from external array
    void loadGrid(int inputGrid[9][9]) {
        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 9; j++) {
                grid[i][j] = inputGrid[i][j];
            }
        }
    }
    
    // Get solved grid
    void getGrid(int outputGrid[9][9]) {
        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 9; j++) {
                outputGrid[i][j] = grid[i][j];
            }
        }
    }
    
    // Solve the puzzle
    bool solvePuzzle() {
        return solve();
    }
    
    // Validate current state
    bool isValidState() {
        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 9; j++) {
                if (grid[i][j] != 0) {
                    int temp = grid[i][j];
                    grid[i][j] = 0;
                    bool valid = isValid(i, j, temp);
                    grid[i][j] = temp;
                    if (!valid) return false;
                }
            }
        }
        return true;
    }
};

// ==================== HELPER FUNCTIONS ====================
string intToString(int value) {
    stringstream ss;
    ss << value;
    return ss.str();
}

// Load grid from GUI
void LoadGridFromGUI() {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            char buffer[10];
            GetWindowText(hGridCells[i][j], buffer, 10);
            int value = atoi(buffer);
            sudokuGrid[i][j] = (value >= 1 && value <= 9) ? value : 0;
        }
    }
}

// Update GUI from grid
void UpdateGUIFromGrid() {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (sudokuGrid[i][j] == 0) {
                SetWindowText(hGridCells[i][j], "");
            } else {
                SetWindowText(hGridCells[i][j], intToString(sudokuGrid[i][j]).c_str());
            }
            
            // Color coding: given numbers are read-only
            if (originalGrid[i][j] != 0) {
                SendMessage(hGridCells[i][j], EM_SETREADONLY, TRUE, 0);
            } else {
                SendMessage(hGridCells[i][j], EM_SETREADONLY, FALSE, 0);
            }
        }
    }
}

// Load new puzzle
void LoadNewPuzzle() {
    // Load next puzzle
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            sudokuGrid[i][j] = samplePuzzles[currentPuzzle][i][j];
            originalGrid[i][j] = samplePuzzles[currentPuzzle][i][j];
        }
    }
    
    // Move to next puzzle
    currentPuzzle = (currentPuzzle + 1) % 5;
    
    UpdateGUIFromGrid();
}

// ==================== EVENT HANDLERS ====================
void HandleSolve() {
    LoadGridFromGUI();
    
    SudokuSolver solver;
    solver.loadGrid(sudokuGrid);
    
    if (!solver.isValidState()) {
        MessageBox(hMainWindow, "Invalid puzzle state!", "Error", MB_OK | MB_ICONERROR);
        return;
    }
    
    if (solver.solvePuzzle()) {
        solver.getGrid(sudokuGrid);
        UpdateGUIFromGrid();
        MessageBox(hMainWindow, "Puzzle solved successfully!", "Success", MB_OK | MB_ICONINFORMATION);
    } else {
        MessageBox(hMainWindow, "No solution exists!", "Info", MB_OK | MB_ICONINFORMATION);
    }
}

void HandleValidate() {
    LoadGridFromGUI();
    
    SudokuSolver solver;
    solver.loadGrid(sudokuGrid);
    
    if (solver.isValidState()) {
        MessageBox(hMainWindow, "Current state is valid!", "Validation", MB_OK | MB_ICONINFORMATION);
    } else {
        MessageBox(hMainWindow, "Current state contains conflicts!", "Validation", MB_OK | MB_ICONWARNING);
    }
}

void HandleClear() {
    // Only clear user-entered numbers, keep original puzzle
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (originalGrid[i][j] == 0) {
                SetWindowText(hGridCells[i][j], "");
                sudokuGrid[i][j] = 0;
            }
        }
    }
}

void HandleNewGame() {
    LoadNewPuzzle();
    MessageBox(hMainWindow, "New puzzle loaded! Fill in the empty cells.", "New Game", MB_OK | MB_ICONINFORMATION);
}

// ==================== WINDOW PROCEDURE ====================
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_CREATE: {
            // Create title
            CreateWindow("STATIC", "Professional Sudoku Solver - Click New Game to Start!", 
                        WS_VISIBLE | WS_CHILD | SS_CENTER,
                        10, 10, 450, 25, hwnd, NULL, GetModuleHandle(NULL), NULL);
            
            // Create 9x9 grid
            for (int i = 0; i < 9; i++) {
                for (int j = 0; j < 9; j++) {
                    int x = 50 + j * 35 + (j / 3) * 5;
                    int y = 50 + i * 35 + (i / 3) * 5;
                    
                    hGridCells[i][j] = CreateWindow("EDIT", "", 
                                                   WS_CHILD | WS_VISIBLE | WS_BORDER | ES_CENTER | ES_NUMBER,
                                                   x, y, 30, 30, hwnd, 
                                                   (HMENU)(ID_EDIT_GRID_START + i * 9 + j), 
                                                   GetModuleHandle(NULL), NULL);
                    
                    SendMessage(hGridCells[i][j], EM_LIMITTEXT, 1, 0);
                }
            }
            
            // Create buttons
            CreateWindow("BUTTON", "New Game", WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
                        50, 400, 80, 35, hwnd, (HMENU)ID_BUTTON_NEW_GAME, GetModuleHandle(NULL), NULL);
            
            CreateWindow("BUTTON", "Solve", WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
                        140, 400, 60, 35, hwnd, (HMENU)ID_BUTTON_SOLVE, GetModuleHandle(NULL), NULL);
            
            CreateWindow("BUTTON", "Validate", WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
                        210, 400, 70, 35, hwnd, (HMENU)ID_BUTTON_VALIDATE, GetModuleHandle(NULL), NULL);
            
            CreateWindow("BUTTON", "Clear", WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
                        290, 400, 60, 35, hwnd, (HMENU)ID_BUTTON_CLEAR, GetModuleHandle(NULL), NULL);
            
            // Initialize grid
            for (int i = 0; i < 9; i++) {
                for (int j = 0; j < 9; j++) {
                    sudokuGrid[i][j] = 0;
                    originalGrid[i][j] = 0;
                }
            }
            
            // Initialize random seed
            srand(time(NULL));
            
            break;
        }
        
        case WM_COMMAND: {
            switch (LOWORD(wParam)) {
                case ID_BUTTON_NEW_GAME:
                    HandleNewGame();
                    break;
                case ID_BUTTON_SOLVE:
                    HandleSolve();
                    break;
                case ID_BUTTON_VALIDATE:
                    HandleValidate();
                    break;
                case ID_BUTTON_CLEAR:
                    HandleClear();
                    break;
            }
            break;
        }
        
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

// ==================== MAIN FUNCTION ====================
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    const char* CLASS_NAME = "SudokuSolver";
    
    WNDCLASS wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    
    RegisterClass(&wc);
    
    hMainWindow = CreateWindowEx(
        0,
        CLASS_NAME,
        "Sudoku Solver - Like Online Games",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 480, 520,
        NULL, NULL, hInstance, NULL
    );
    
    if (hMainWindow == NULL) {
        return 0;
    }
    
    ShowWindow(hMainWindow, nCmdShow);
    
    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    
    return 0;
}

#include <iostream>
#include <vector>
#include <windows.h> // Для Sleep

using namespace std;

const int ROWS = 20;
const int COLS = 40;

void printGrid(const vector<vector<int>>& grid) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            cout << (grid[i][j] ? "#" : "-");
        }
        cout << endl;
    }
}

int countNeighbors(const vector<vector<int>>& grid, int r, int c) {
    int count = 0;
    for (int i = -1; i <= 1; ++i) {
        for (int j = -1; j <= 1; ++j) {
            if (i == 0 && j == 0) continue;
            int nr = r + i, nc = c + j;
            if (nr >= 0 && nr < ROWS && nc >= 0 && nc < COLS)
                count += grid[nr][nc];
        }
    }
    return count;
}

int main() {
    vector<vector<int>> grid(ROWS, vector<int>(COLS, 0));
    // Начальная фигура "Планер"
    grid[1][2] = 1; grid[2][3] = 1; grid[3][1] = 1;
    grid[3][2] = 1; grid[3][3] = 1;

    while (true) {
        system("cls"); // Очистка консоли (Windows)
        printGrid(grid);
        
        vector<vector<int>> nextGrid = grid;
        for (int i = 0; i < ROWS; ++i) {
            for (int j = 0; j < COLS; ++j) {
                int n = countNeighbors(grid, i, j);
                if (grid[i][j]) nextGrid[i][j] = (n == 2 || n == 3);
                else nextGrid[i][j] = (n == 3);
            }
        }
        grid = nextGrid;
        Sleep(100); // Задержка
    }
    return 0;
}
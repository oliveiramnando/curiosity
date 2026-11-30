#include <raylib.h>
#include <array>
#include <vector>
#include <iostream>

#include "button.hpp"

constexpr int PARTICLE_SIZE{3};
constexpr int CELL_SIZE{PARTICLE_SIZE};

constexpr int SCREEN_WIDTH = 900;
constexpr int SCREEN_HEIGHT = 500; constexpr int COLS = SCREEN_WIDTH / CELL_SIZE; 
constexpr int ROWS = SCREEN_HEIGHT / CELL_SIZE; 


enum class CellType {
    Empty=0,
    Stone=1,
    Sand=2,
};

// [rows, col] == [y,x]
std::array<std::array<CellType, COLS>, ROWS> grid{};

bool isEmpty(int row, int col)
{   // check if cell is bounds
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS)
    {
        return false;
    }
    return grid[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)] == CellType::Empty;
}

void moveParticle(int row, int col, int newRow, int newCol)
{
    grid[newRow][newCol] = grid[row][col];
    grid[row][col] = CellType::Empty;
}

void updateParticle(int row, int col)
{
    if (isEmpty(row + 1, col))
    {
        moveParticle(row, col, row + 1, col);
    }
    else if (isEmpty(row + 1, col - 1))
    {
        moveParticle(row, col, row + 1, col - 1);
    }
    else if (isEmpty(row + 1, col + 1))
    {
        moveParticle(row, col, row + 1, col + 1);
    }
}

void updateGrid()
{
    for (int r = ROWS-1; r >= 0; --r)
    {
        for (int c = 0; c < COLS; ++c)
        {
            if (grid[r][c] == CellType::Sand)
            {
                updateParticle(r, c);
            }
        }
    }
}


int main()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Sand Simulator");
    SetTargetFPS(60);

    CellType element = CellType::Sand;

    std::vector<btncoord> btns = getBtns();

    while (!WindowShouldClose())
    {
        btnBar();
        Vector2 mouse = GetMousePosition();

        if (BtnType btn = checkBtn(mouse, btns); IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && btn != BtnType::Empty)
        {
            switch (btn)
            {
                case BtnType::Sand:
                    element = CellType::Sand;
                    break;
                case BtnType::Stone:
                    element = CellType::Stone;
                    break;
                default:
                    break;
            }
        } 

        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
        {
            int x = mouse.x / static_cast<int>(CELL_SIZE);
            int y = mouse.y / static_cast<int>(CELL_SIZE);

            if (isEmpty(y, x))
            {
                switch (element)
                {
                    case CellType::Sand:
                        grid[y][x] = element;
                        break;
                    case CellType::Stone:
                        if (isEmpty(y, x+1) && isEmpty(y+1,x) && isEmpty(y+1, x+1))
                        {
                            grid[y][x] = element;
                            grid[y+1][x] = element;
                            grid[y][x+1] = element;
                            grid[y+1][x+1] = element;
                        }
                        break;
                    default:
                        break;
                }
            }
        }

        updateGrid();
 
        // render
        BeginDrawing();
        ClearBackground(BLACK);

        for (int r = 0; r < ROWS; ++r)
        {
            for (int c = 0; c < COLS; ++c)
            {
                Color color;
                switch (grid[r][c])
                {
                    case CellType::Sand:
                        color = YELLOW;
                        break;
                    case CellType::Stone:
                        color = GRAY;
                        break;
                    default:
                        continue;
                }
                DrawRectangle(c * static_cast<int>(CELL_SIZE), r * static_cast<int>(CELL_SIZE), 
                                  static_cast<int>(PARTICLE_SIZE), static_cast<int>(PARTICLE_SIZE), color);
            }
        }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}


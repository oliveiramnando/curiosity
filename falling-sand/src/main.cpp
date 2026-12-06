#include <raylib.h>
#include <array>
#include <vector>
#include <iostream> 
#include <random>
#include <set>

#include "button.hpp"

constexpr int PARTICLE_SIZE{3};
constexpr int CELL_SIZE{PARTICLE_SIZE};

constexpr int SCREEN_WIDTH = 1000;
constexpr int SCREEN_HEIGHT = 600; 
constexpr int COLS = SCREEN_WIDTH / CELL_SIZE; 
constexpr int ROWS = SCREEN_HEIGHT / CELL_SIZE; 


enum class CellType {
    Empty=0,
    Sand=1,
    Stone=2,
    Water=3,
    Smoke=4,
    Border=10,
};

// [rows, col] == [y,x]
std::array<std::array<CellType, COLS>, ROWS> grid{};
std::array<std::array<bool, COLS>, ROWS> updated{};

bool isEmpty(int row, int col)
{   // check if cell is bounds
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS)
    {
        return false;
    }
    return grid[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)] == CellType::Empty;
}

CellType checkParticle(int row, int col)
{
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS)
    {
        return CellType::Border;
    }
    return grid[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)];
}

bool freeSpace(int row, int col, int direction, const CellType& element, int& freeCol)
{
    // flatten water as much as possible
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS)
    {
        return false;
    }

    if (direction == 0)
    {
        for (int c = col; c > 0; --c)
        {
            if (isEmpty(row, c))
            {
                freeCol = c;
                return true;
            }
            if (checkParticle(row, c) != element)
            {
                break;
            }
        }
        for (int c = col; c <= COLS; ++c) 
        {
            if (isEmpty(row, c))
            {
                freeCol = c;
                return true;
            }
            if (checkParticle(row, c) != element)
            {
                break;
            }
        }
        return false;
    }
    if (direction == 1) 
    {
        for (int c = col; c <= COLS; ++c) 
        {
            if (isEmpty(row, c))
            {
                freeCol = c;
                return true;
            }
            if (checkParticle(row, c) != element)
            {
                break;
            }
        }
        for (int c = col; c > 0; --c)
        {
            if (isEmpty(row, c))
            {
                freeCol = c;
                return true;
            }
            if (checkParticle(row, c) != element)
            {
                break;
            }
        }
    }

    return false;
}

void moveParticle(int row, int col, int newRow, int newCol)
{
    grid[newRow][newCol] = grid[row][col];
    grid[row][col] = CellType::Empty;

    updated[newRow][newCol] = true;
    updated[row][col] = false;
}

void updateSand(int row, int col)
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

void updateWater(int row, int col)
{
    if (isEmpty(row + 1, col))
    {
        moveParticle(row, col, row + 1, col);
        return;
    }

    // water moves horizontally when it is on top of a water particle, and there is space to either the left side or the right
    // if water is on top of another water particle, then check left and right, if not one direction then the other, if no space, then leave on top
    int randDirection = rand() % 2; // 0 is left, 1 is right
    int freeCol{};
    if (freeSpace(row + 1, col, randDirection, CellType::Water, freeCol)) 
    {
        moveParticle(row, col, row+1, freeCol);
        return;
    }

    // run off slope: 
    if (isEmpty(row, col-1) && !isEmpty(row,col+1) && checkParticle(row, col+1) != CellType::Water)
    {
        moveParticle(row, col, row, col-1);
        return;
    }
    if (isEmpty(row, col+1) && !isEmpty(row,col-1) && checkParticle(row, col-1) != CellType::Water)
    {
        moveParticle(row, col, row, col+1);
        return;
    }
}

void updateSmoke(int row, int col)
{
    if (isEmpty(row - 1, col))
    {
        moveParticle(row, col, row - 1, col);
        return;
    }

    // water moves horizontally when it is on top of a water particle, and there is space to either the left side or the right
    // if water is on top of another water particle, then check left and right, if not one direction then the other, if no space, then leave on top
    int randDirection = rand() % 2; // 0 is left, 1 is right
    int freeCol{};
    if (freeSpace(row - 1, col, randDirection, CellType::Smoke, freeCol)) 
    {
        moveParticle(row, col, row-1, freeCol);
        return;
    }

    // run off slope: 
    if (isEmpty(row, col-1) && !isEmpty(row,col+1) && checkParticle(row, col+1) != CellType::Smoke)
    {
        moveParticle(row, col, row, col-1);
        return;
    }
    if (isEmpty(row, col+1) && !isEmpty(row,col-1) && checkParticle(row, col-1) != CellType::Smoke)
    {
        moveParticle(row, col, row, col+1);
        return;
    }
}

void updateGrid()
{
    for (auto& row : updated)
    {
        row.fill(false);
    }
    for (int r = ROWS-1; r >= 0; --r)
    {
        for (int c = 0; c < COLS; ++c)
        {
            if (updated[r][c])
            {
                continue;
            }

            if (grid[r][c] == CellType::Sand)
            {
                updateSand(r, c);
            }
            else if (grid[r][c] == CellType::Water)
            {
                updateWater(r, c);
            }
            else if (grid[r][c] == CellType::Smoke)
            {
                updateSmoke(r, c);
            }
        }
    }
}

std::vector<std::array<int, 2>> stoneChunk(int row, int col)
{
    // pass in row and col; find the 4 block chunk its 
    std::vector<std::array<int, 2>> stoneChunk{};

    // convert to grid size, and then convert to chunk size
    row = row / PARTICLE_SIZE;
    col = col / PARTICLE_SIZE;
    
    int chunkRow = 2 * (row / 2);
    int chunkCol = 2 * (col / 2 ); 

    std::array<int, 2> topLeft{ chunkRow, chunkCol };
    std::array<int, 2> topRight{ chunkRow + 1, chunkCol };
    std::array<int, 2> bottomLeft{ chunkRow, chunkCol + 1 };
    std::array<int, 2> bottomRight{ chunkRow + 1, chunkCol + 1};

    stoneChunk.push_back(topLeft);
    stoneChunk.push_back(topRight);
    stoneChunk.push_back(bottomLeft);
    stoneChunk.push_back(bottomRight);

    return stoneChunk;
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
                case BtnType::Water:
                    element = CellType::Water;
                    break;
                case BtnType::Smoke:
                    element = CellType::Smoke;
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
                std::vector<std::array<int, 2>> chunk = stoneChunk(mouse.y, mouse.x);
                switch (element)
                {
                    case CellType::Sand:
                        grid[y][x] = element;
                        break;
                    case CellType::Stone:
                        for (auto& [r, c] : chunk)
                        {
                            if (!isEmpty(r, c))
                            {
                                break;
                            }
                        }

                        for (auto& [r, c] : chunk)
                        {
                            grid[r][c] = element; 
                        }

                        break;
                    case CellType::Water:
                        grid[y][x] = element;
                        break;
                    case CellType::Smoke:
                        grid[y][x] = element;
                        updated[y][x] = false;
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
                        color = DARKGRAY;
                        break;
                    case CellType::Water:
                        color = BLUE;
                        break;
                    case CellType::Smoke:
                        color = LIGHTGRAY;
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


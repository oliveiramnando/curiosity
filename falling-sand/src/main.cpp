#include <raylib.h>
#include <array>
#include <vector>
#include <iostream> 

#include "button.hpp"
#include "config.hpp"
#include "particle.hpp"
#include "grid.hpp"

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


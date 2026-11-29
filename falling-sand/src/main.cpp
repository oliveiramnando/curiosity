#include <raylib.h>
#include <array>

constexpr int PARTICLE_SIZE{4};
constexpr int CELL_SIZE{PARTICLE_SIZE};

constexpr int SCREEN_WIDTH = 900;
constexpr int SCREEN_HEIGHT = 500;
constexpr int COLS = SCREEN_WIDTH / CELL_SIZE; 
constexpr int ROWS = SCREEN_HEIGHT / CELL_SIZE; 


enum class CellType {
    Empty=0,
    Sand=1,
};

// rows, col ;; y , x
std::array<std::array<CellType, COLS>, ROWS> grid{};

bool isEmpty(int row, int col)
{   // check if cell is bounds
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS)
    {
        return false;
    }
    return grid[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)] == CellType::Empty;
}

void moveParticle(const int& row, const int& col, const int& newRow, const int& newCol)
{
    grid[newRow][newCol] = grid[row][col];
    grid[row][col] = CellType::Empty;
}

void updateParticle(const int& row, const int& col)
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

    while (!WindowShouldClose())
    {
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
        {
            Vector2 mouse = GetMousePosition();
            int x = mouse.x / static_cast<int>(CELL_SIZE);
            int y = mouse.y / static_cast<int>(CELL_SIZE);

            if (isEmpty(y, x))
            {
                grid[y][x] = CellType::Sand;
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
                if (grid[r][c] == CellType::Sand)
                {
                    DrawRectangle(c * static_cast<int>(CELL_SIZE), r * static_cast<int>(CELL_SIZE), 
                                  static_cast<int>(PARTICLE_SIZE), static_cast<int>(PARTICLE_SIZE), YELLOW);
                }
            }
        }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}


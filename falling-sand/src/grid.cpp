#include "grid.hpp"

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
    // flatten as much as possible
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

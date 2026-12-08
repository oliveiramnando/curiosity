#include "particle.hpp"

#include "grid.hpp"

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

#pragma once


enum class CellType {
    Empty=0,
    Sand=1,
    Stone=2,
    Water=3,
    Smoke=4,
    Border=10,
};

void updateSand(int row, int col);
void updateWater(int row, int col);
void updateSmoke(int row, int col);



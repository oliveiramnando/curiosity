#pragma once

#include "config.hpp"
#include "particle.hpp"
#include <array>

// [rows, col] == [y,x]
inline std::array<std::array<CellType, COLS>, ROWS> grid{};
inline std::array<std::array<bool, COLS>, ROWS> updated{};

bool isEmpty(int row, int col);
CellType checkParticle(int row, int col);
bool freeSpace(int row, int col, int direction, const CellType& element, int& freeCol);
void moveParticle(int row, int col, int newRow, int newCol);



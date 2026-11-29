#pragma once

#include <raylib.h>
#include <string>

namespace Button {
    constexpr int BTN_WIDTH = 100;
    constexpr int BTN_HEIGHT = 50;
    constexpr int FONT_SIZE = 15;
}

void drawButton(int x, int y, std::string name);
void btnBar();


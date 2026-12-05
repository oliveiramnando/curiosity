#pragma once

#include <raylib.h>
#include <string>
#include <vector>

namespace Button 
{
    constexpr int BTN_WIDTH = 100;
    constexpr int BTN_HEIGHT = 50;
    constexpr int FONT_SIZE = 15;
    inline constexpr int NUM_BTN = 4;
}

struct btncoord 
{
    int x;
    int y;
};

enum class BtnType
{
    Empty=0,
    Sand=1,
    Stone=2,
    Water=3,
    Smoke=4,
};


void drawButton(int x, int y, std::string name);
void btnBar();
std::vector<btncoord> getBtns();
BtnType checkBtn(Vector2 mouse, const std::vector<btncoord>& btns);



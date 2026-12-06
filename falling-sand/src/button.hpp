#pragma once

#include <raylib.h>
#include <string>
#include <vector>
#include <array>
#include <string>

namespace Button 
{
    constexpr int BTN_WIDTH = 100;
    constexpr int BTN_HEIGHT = 50;
    constexpr int FONT_SIZE = 15;
    inline constexpr int NUM_BTN = 4;
    inline std::array<std::string, Button::NUM_BTN> ButtonList{"Sand", "Stone", "Water", "Smoke"};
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



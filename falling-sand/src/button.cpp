#include "button.hpp"


void drawButton(int x, int y, int width, int height, std::string name)
{
    Rectangle btn(x, y, width, height);
    DrawRectangleRounded(btn, 0.5, 4, LIGHTGRAY);

    // center text :=   (btnWidth - txtwdith) / 2 = offset x from btn.x 
    int offsetX = (width - MeasureText(name.c_str(), Button::FONT_SIZE))/2;
    int offsetY = (height - Button::FONT_SIZE)/2;
    DrawText(name.c_str(), x + offsetX, y + offsetY, Button::FONT_SIZE, BLACK);
}

void btnBar()
{
    int screenWidth = GetScreenWidth();
    int barHeight = GetScreenHeight()/7;
    DrawRectangle( 0, 0, screenWidth, barHeight, DARKGRAY);
    // top left == 0,0; bottom right == 500, 900/7
    int centerY = (barHeight - Button::BTN_HEIGHT)/2;  

    // make this into for loop
    drawButton(centerY, centerY, Button::BTN_WIDTH, Button::BTN_HEIGHT, "Sand");
    drawButton(centerY*2 + Button::BTN_WIDTH, centerY, Button::BTN_WIDTH, Button::BTN_HEIGHT, "Stone");
    drawButton(centerY*3 + Button::BTN_WIDTH*2, centerY, Button::BTN_WIDTH, Button::BTN_HEIGHT, "Water");
    drawButton(centerY*4 + Button::BTN_WIDTH*3, centerY, Button::BTN_WIDTH, Button::BTN_HEIGHT, "Smoke");
}

std::vector<btncoord> getBtns()
{
    std::vector<btncoord> btns;
    int barHeight = GetScreenHeight()/7;
    int centerY = (barHeight - Button::BTN_HEIGHT)/2;  
    for (int i = 0; i < Button::NUM_BTN; ++i)
    {
        int x = centerY*(i+1) + (Button::BTN_WIDTH*i);
        btncoord btn{x, centerY};
        btns.push_back(btn); 
    }

    return btns;
}


BtnType checkBtn(Vector2 mouse, const std::vector<btncoord>& btns)
{
    int i = 0;
    for (const auto& [x, y] : btns)
    {
        Rectangle btn(x, y, Button::BTN_WIDTH, Button::BTN_HEIGHT); 
        if (CheckCollisionPointRec(mouse, btn))
        {
            if (i == 0)
            {
                return BtnType::Sand;
            }
            if (i == 1)
            {
                return BtnType::Stone;
            }
            if (i == 2)
            {
                return BtnType::Water;
            }
            return BtnType::Smoke;
        }
        ++i;
    }
    return BtnType::Empty;
}


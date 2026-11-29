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
    drawButton(centerY, centerY, Button::BTN_WIDTH, Button::BTN_HEIGHT, "Sand");
    
}




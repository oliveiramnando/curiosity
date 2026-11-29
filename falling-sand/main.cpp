#include <raylib.h>
#include <vector>
#include <map>

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

using namespace std;

constexpr float PARTICLE_RADIUS = 2.0;

Rectangle fallBtn{10, 10, 100, 40};

struct SandParticle 
{
    int x, y;
    float v;
    bool falling = true;
};

vector<SandParticle> sand;
map<int,int> stationary;

void drawSand(SandParticle s)
{
    DrawCircle(s.x, s.y, PARTICLE_RADIUS, YELLOW);
}

int main()
{
    InitWindow(900, 500, "Sand Simulator");
    SetTargetFPS(60);

    int mouseX = GetMouseX();
    int mouseY = GetMouseY();

    int screenHeight = GetScreenHeight();

    while (!WindowShouldClose())
    {
        ClearBackground(BLACK);
        BeginDrawing();

        mouseX = GetMouseX();
        mouseY = GetMouseY();

        if (!sand.empty())
        {
            for (auto& s : sand)
            {
                drawSand(s);
                
                if (!s.falling)
                {
                    continue;
                }

                Vector2 currCenter(s.x, s.y);
                Vector2 nxtCenter(s.x, stationary[s.x]);

                // check collision with other particles here
                if (CheckCollisionCircles(currCenter, PARTICLE_RADIUS, nxtCenter, PARTICLE_RADIUS))
                {
                    s.falling = false;
                    stationary[s.x] = s.y;
                }
                else if (s.y + 4 + 1 >= screenHeight)    // check screen collision
                {
                    s.y = screenHeight - 4;
                    s.falling = false;
                    stationary[s.x] = s.y;
                }
                else // fall
                {
                    s.y += 1;
                }    
            }
        }

        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
        {
            SandParticle s{};
            s.x = mouseX;
            s.y = mouseY;
            sand.push_back(s);
            mouseX = GetMouseX();
            mouseY = GetMouseY();
        }
        
        EndDrawing();
    }

    CloseWindow();
    return 0;
}


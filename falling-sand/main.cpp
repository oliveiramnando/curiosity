#include <raylib.h>
#include <vector>

using namespace std;

struct SandParticle 
{
    int x, y;
};

void drawSand(SandParticle s)
{
    DrawRectangle(s.x, s.y, 4, 4, YELLOW);
}

int main()
{
    InitWindow(900, 500, "Sand Simulator");
    SetTargetFPS(60);

    vector<SandParticle> sand;

    while (!WindowShouldClose())
    {
        ClearBackground(BLACK);
        BeginDrawing();

        if (!sand.empty())
        {
            for (auto& s : sand)
            {
                drawSand(s);
            }
        }

        int x = GetMouseX();
        int y = GetMouseY();

        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
        {
            SandParticle s{};
            s.x = x;
            s.y = y;
            sand.push_back(s);
            x = GetMouseX();
            y = GetMouseY();
        }
        
        EndDrawing();
    }

    CloseWindow();
    return 0;
}


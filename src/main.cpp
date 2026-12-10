#include "raylib.h"
#include "bsp_generator.h"
#include "map.h"
#include "rogue_generator.h"
#include <cstdlib>
#include <ctime>

int main()
{
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    const int mapWidth = 81;
    const int mapHeight = 45;
    const int cellSize = 16;

    InitWindow(mapWidth * cellSize, mapHeight * cellSize, "Dungeon Generator");
    SetTargetFPS(60);

    DungeonMap map(mapWidth, mapHeight);
    BSPGenerator bspGenerator;
    RogueGenerator rogueGenerator;
    bool useBSP = true;
    auto regenerate = [&]()
    {
        if (useBSP)
            bspGenerator.generate(map);
        else
            rogueGenerator.generate(map);
    };
    regenerate();

    while (!WindowShouldClose())
    {
        if (IsKeyPressed(KEY_ONE))
        {
            useBSP = false;
            regenerate();
        }
        if (IsKeyPressed(KEY_TWO))
        {
            useBSP = true;
            regenerate();
        }
        if (IsKeyPressed(KEY_R))
        {
            regenerate();
        }

        BeginDrawing();
        ClearBackground(BLACK);

        for (int y = 0; y < map.height; y++)
        {
            for (int x = 0; x < map.width; x++)
            {
                auto tile = map.getTile(x, y);
                if (!tile || *tile == Tile::Void) continue;

                int px = x * cellSize + 3;
                int py = y * cellSize;

                switch (*tile)
                {
                    case Tile::Wall:
                        DrawText("#", px, py, cellSize, GRAY);
                        break;
                    case Tile::Floor:
                        DrawText(".", px, py, cellSize, DARKGREEN);
                        break;
                    case Tile::Corridor:
                        DrawText("#", px, py, cellSize, DARKGRAY);
                        break;
                    case Tile::Door:
                        DrawText("+", px, py, cellSize, BROWN);
                        break;
                    case Tile::Stairs:
                        DrawText(">", px, py, cellSize, YELLOW);
                        break;
                    default:
                        break;
                }
            }
        }

        const char* label = useBSP
            ? "[R] New Dungeon  [1] Rogue  [2] BSP (Current: BSP)"
            : "[R] New Dungeon  [1] Rogue  [2] BSP (Current: Rogue)";
        DrawText(label, 10, mapHeight * cellSize - 22, 16, LIGHTGRAY);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
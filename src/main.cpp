#include "raylib.h"
#include "map.h"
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
    map.generate();

    while (!WindowShouldClose())
    {
        if (IsKeyPressed(KEY_R))
        {
            map.generate();
        }

        BeginDrawing();
        ClearBackground(BLACK);

        for (int y = 0; y < map.height; ++y)
        {
            for (int x = 0; x < map.width; ++x)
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

        DrawText("[R] Generate New Dungeon", 10, mapHeight * cellSize - 22, 16, LIGHTGRAY);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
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
                bool even = ((x + y) % 2 == 0);
                int rx = x * cellSize;
                int ry = y * cellSize;
                int cx = rx + cellSize / 2;
                int cy = ry + cellSize / 2;

                Tile tile = map.getTile(x, y).value_or(Tile::Void);

                Color cellColor;
                switch (tile)
                {
                    case Tile::Wall:
                        cellColor = even ? Color{74, 78, 86, 255} : Color{82, 86, 94, 255};
                        break;
                    case Tile::Floor:
                        cellColor = even ? Color{176, 179, 184, 255} : Color{164, 167, 172, 255};
                        break;
                    case Tile::Corridor:
                        cellColor = even ? Color{122, 126, 134, 255} : Color{112, 116, 124, 255};
                        break;
                    case Tile::Door:
                        cellColor = even ? Color{208, 140, 62, 255} : Color{194, 128, 54, 255};
                        break;
                    case Tile::Stairs:
                        cellColor = even ? Color{224, 190, 68, 255} : Color{210, 176, 60, 255};
                        break;
                    case Tile::Void:
                    default:
                        cellColor = even ? Color{22, 23, 27, 255} : Color{29, 30, 35, 255};
                        break;
                }

                DrawRectangle(rx, ry, cellSize, cellSize, cellColor);

                auto drawCenteredGlyph = [&](const char* glyph, Color color)
                {
                    int tw = MeasureText(glyph, cellSize);
                    DrawText(glyph, rx + (cellSize - tw) / 2, ry, cellSize, color);
                };

                switch (tile)
                {
                    case Tile::Wall:
                        DrawRectangleLines(rx, ry, cellSize, cellSize, Color{60, 64, 72, 255});
                        break;
                    case Tile::Floor:
                        DrawCircle(cx, cy, 1.75f, Color{120, 124, 132, 255});
                        break;
                    case Tile::Door:
                        drawCenteredGlyph("+", Color{45, 28, 12, 255});
                        break;
                    case Tile::Stairs:
                        drawCenteredGlyph(">", Color{45, 38, 12, 255});
                        break;
                    default:
                        break;
                }
            }
        }

        DrawRectangle(0, mapHeight * cellSize - 26, mapWidth * cellSize, 26, Color{15, 16, 20, 210});
        const char* label = useBSP
            ? "[R] New Dungeon  [1] Rogue  [2] BSP (Current: BSP)"
            : "[R] New Dungeon  [1] Rogue  [2] BSP (Current: Rogue)";
        DrawText(label, 10, mapHeight * cellSize - 21, 16, LIGHTGRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
#ifndef dungeonMap_h
#define dungeonMap_h

#include "tile.h"
#include "room.h"

#include <vector>
#include <optional>
#include <algorithm>
#include <cstdlib>
#include <ctime>

class DungeonMap
{
public:
    int width, height;
    int margin; // minimum room clearance from sector edges; also limits room size.
    std::vector<Tile> tiles;
    std::vector<Room> rooms;

    DungeonMap(int w, int h, int roomsNumber = 9, int roomMargin = 2) : width(w), height(h), margin(roomMargin), tiles(w * h, Tile::Void), rooms(roomsNumber) { srand(time(0)); }

    std::optional<Tile> getTile(int x, int y)
    {
        if (x < 0 || x >= width || y < 0 || y >= height)
        {
            return std::nullopt;
        }
        return tiles[y * width + x];
    }

    void setTile(int x, int y, Tile type)
    {
        if (x < 0 || x >= width || y < 0 || y >= height)
        {
            return;
        }
        tiles[y * width + x] = type;
    }

    void generateWalls()
    {
        for (int y = 0; y < height; y++)
        {
            for (int x = 0; x < width; x++)
            {
                if (getTile(x, y) != Tile::Void)
                    continue;

                bool nearFloor = false;
                for (int dy = -1; dy <= 1; dy++)
                {
                    for (int dx = -1; dx <= 1; dx++)
                    {
                        if (getTile(x + dx, y + dy) == Tile::Floor)
                        {
                            nearFloor = true;
                        }
                    }
                }
                if (nearFloor)
                    setTile(x, y, Tile::Wall);
            }
        }
    }
};

#endif

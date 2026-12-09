#ifndef dungeonMap_h
#define dungeonMap_h

#include <vector>
#include <optional>

enum class Tile
{
    Wall,
    Floor,
    Corridor,
    Door,
    Stairs,
    Void
};
// void means tile with nothing

struct Room
{
    int x = 0, y = 0, w = 0, h = 0;
    bool exists = false;
    bool connected = false;

    int centerX() const { return x + w / 2; }
    int centerY() const { return y + h / 2; }
};
// move to room.h

class DungeonMap
{
public:
    int width, height;
    int margin; // Minimum room clearance from sector edges; also limits room size.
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

    void generate()
    {
        std::fill(tiles.begin(), tiles.end(), Tile::Void);
        int sectorWidth = width / 3;
        int sectorHeight = height / 3;
        int gx, gy; // cords in 2d matrix cause we are using 1d for efficiency
        for (size_t i = 0; i < rooms.size(); i++)
        {
            rooms[i].exists = (rand() % 100) < 70; // 85% chance for room to exist
            gx = i % 3;
            gy = i / 3;
            if (rooms[i].exists == true)
            {

                rooms[i].w = 4 + rand() % (sectorWidth - 2 * margin - 4);
                rooms[i].h = 4 + rand() % (sectorHeight - 2 * margin - 4);
                int minX = gx * sectorWidth + margin;
                int maxX = (gx + 1) * sectorWidth - rooms[i].w - margin;
                rooms[i].x = minX + rand() % (maxX - minX + 1);
                int minY = gy * sectorHeight + margin;
                int maxY = (gy + 1) * sectorHeight - rooms[i].h - margin;
                rooms[i].y = minY + rand() % (maxY - minY + 1);
            }
            else
            {
                rooms[i].w = 1;
                rooms[i].h = 1;
                rooms[i].x = gx * sectorWidth + sectorWidth / 2;
                rooms[i].y = gy * sectorHeight + sectorHeight / 2;
            }
            for (size_t y = rooms[i].y; y < rooms[i].y + rooms[i].h; y++)
            {
                for (size_t x = rooms[i].x; x < rooms[i].x + rooms[i].w; x++)
                {
                    setTile(x, y, Tile::Floor);
                }
                
            }
            
        }

        // if room has no rooms around, then it is just long corridor
    }
};

#endif
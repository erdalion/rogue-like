    #ifndef dungeonMap_h
    #define dungeonMap_h

    #include <vector>
    #include <optional>
    #include <algorithm>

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

        void generate()
        {
            std::fill(tiles.begin(), tiles.end(), Tile::Void);
            int sectorWidth = width / 3;
            int sectorHeight = height / 3;
            int gx, gy; // cords in 2d matrix cause we are using 1d for efficiency
            for (size_t i = 0; i < rooms.size(); i++)
            {
                rooms[i].connected = false;
                rooms[i].exists = (rand() % 100) < 85; // 85% chance for room to exist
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

                    for (size_t y = rooms[i].y; y < rooms[i].y + rooms[i].h; y++)
                    {
                        for (size_t x = rooms[i].x; x < rooms[i].x + rooms[i].w; x++)
                        {
                            setTile(x, y, Tile::Floor);
                        }
                    }
                }
                else
                {
                    rooms[i].w = 1;
                    rooms[i].h = 1;
                    rooms[i].x = gx * sectorWidth + sectorWidth / 2;
                    rooms[i].y = gy * sectorHeight + sectorHeight / 2;
                }
            }

            // generate corridors using Randomized Prim's algorithm
            int startingRoom = rand() % rooms.size();
            rooms[startingRoom].connected = true;
            int connectedCount = 1;
            while (connectedCount < rooms.size())
            {
                std::vector<std::pair<int, int>> candidates;
                for (size_t i = 0; i < rooms.size(); i++)
                {
                    int cx = i % 3;
                    int cy = i / 3;
                    if (rooms[i].connected)
                    {

                        if (cx - 1 >= 0)
                        {
                            if (rooms[cy * 3 + cx - 1].connected == false)
                            {
                                candidates.push_back({i, cy * 3 + cx - 1});
                            }
                        }
                        if (cx + 1 < 3)
                        {
                            if (rooms[cy * 3 + cx + 1].connected == false)
                            {
                                candidates.push_back({i, cy * 3 + cx + 1});
                            }
                        }
                        if (cy - 1 >= 0)
                        {
                            if (rooms[(cy - 1) * 3 + cx].connected == false)
                            {
                                candidates.push_back({i, i - 3});
                            }
                        }
                        if (cy + 1 < 3)
                        {
                            if (rooms[(cy + 1) * 3 + cx].connected == false)
                            {
                                candidates.push_back({i, i + 3});
                            }
                        }
                    }
                }
                std::pair<int, int> pickedPair = candidates[rand() % candidates.size()];
                rooms[pickedPair.second].connected = true;
                connectedCount++;
                ConnectRooms(pickedPair.first, pickedPair.second);
                GenerateWalls();
            }
        }

        void ConnectRooms(int roomAindex, int roomBindex)
        {
            if (roomAindex > roomBindex)
                std::swap(roomAindex, roomBindex);
            Room &a = rooms[roomAindex];
            Room &b = rooms[roomBindex];
            int doorAx, doorAy, doorBx, doorBy;

            if (roomBindex - roomAindex == 1) // horizontal
            {
                doorAx = a.exists ? (a.x + a.w) : a.x;
                doorAy = a.exists ? (a.y + rand() % a.h) : a.y;
                doorBx = b.exists ? (b.x - 1) : b.x;
                doorBy = b.exists ? (b.y + rand() % b.h) : b.y;

                int turnX = (doorAx + 1) + rand() % (doorBx - doorAx - 1);

                for (int x = doorAx; x <= turnX; ++x)
                    setTile(x, doorAy, Tile::Corridor);
                for (int y = std::min(doorAy, doorBy); y <= std::max(doorAy, doorBy); ++y)
                    setTile(turnX, y, Tile::Corridor);
                for (int x = turnX; x <= doorBx; ++x)
                    setTile(x, doorBy, Tile::Corridor);
            }
            else if (roomBindex - roomAindex == 3) // vertical
            {
                doorAx = a.exists ? (a.x + rand() % a.w) : a.x;
                doorAy = a.exists ? (a.y + a.h) : a.y;
                doorBx = b.exists ? (b.x + rand() % b.w) : b.x;
                doorBy = b.exists ? (b.y - 1) : b.y;

                int turnY = (doorAy + 1) + rand() % (doorBy - doorAy - 1);

                for (int y = doorAy; y <= turnY; ++y)
                    setTile(doorAx, y, Tile::Corridor);
                for (int x = std::min(doorAx, doorBx); x <= std::max(doorAx, doorBx); ++x)
                    setTile(x, turnY, Tile::Corridor);
                for (int y = turnY; y <= doorBy; ++y)
                    setTile(doorBx, y, Tile::Corridor);
            }

            if (a.exists)
                setTile(doorAx, doorAy, Tile::Door);
            if (b.exists)
                setTile(doorBx, doorBy, Tile::Door);
        }

        void GenerateWalls()
        {
            for (int y = 0; y < height; ++y)
            {
                for (int x = 0; x < width; ++x)
                {
                    if (getTile(x, y) != Tile::Void)
                        continue;

                    bool nearFloor = false;
                    for (int dy = -1; dy <= 1; ++dy)
                    {
                        for (int dx = -1; dx <= 1; ++dx)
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
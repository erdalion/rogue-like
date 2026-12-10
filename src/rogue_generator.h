#ifndef ROGUE_GENERATOR_H
#define ROGUE_GENERATOR_H

#include "map.h"

#include <algorithm>
#include <cstdlib>
#include <utility>
#include <vector>

class RogueGenerator
{
public:
    void generate(DungeonMap& map)
    {
        std::fill(map.tiles.begin(), map.tiles.end(), Tile::Void);
        map.rooms.assign(9, Room{});
        int sectorWidth = map.width / 3;
        int sectorHeight = map.height / 3;
        int gx, gy; // cords in 2d matrix cause we are using 1d for efficiency
        for (size_t i = 0; i < map.rooms.size(); i++)
        {
            map.rooms[i].connected = false;
            map.rooms[i].exists = (rand() % 100) < 85; // 85% chance for room to exist
            gx = i % 3;
            gy = i / 3;
            if (map.rooms[i].exists == true)
            {
                map.rooms[i].w = 4 + rand() % (sectorWidth - 2 * map.margin - 4);
                map.rooms[i].h = 4 + rand() % (sectorHeight - 2 * map.margin - 4);
                int minX = gx * sectorWidth + map.margin;
                int maxX = (gx + 1) * sectorWidth - map.rooms[i].w - map.margin;
                map.rooms[i].x = minX + rand() % (maxX - minX + 1);
                int minY = gy * sectorHeight + map.margin;
                int maxY = (gy + 1) * sectorHeight - map.rooms[i].h - map.margin;
                map.rooms[i].y = minY + rand() % (maxY - minY + 1);

                for (size_t y = map.rooms[i].y; y < map.rooms[i].y + map.rooms[i].h; y++)
                {
                    for (size_t x = map.rooms[i].x; x < map.rooms[i].x + map.rooms[i].w; x++)
                    {
                        map.setTile(x, y, Tile::Floor);
                    }
                }
            }
            else
            {
                map.rooms[i].w = 1;
                map.rooms[i].h = 1;
                map.rooms[i].x = gx * sectorWidth + sectorWidth / 2;
                map.rooms[i].y = gy * sectorHeight + sectorHeight / 2;
            }
        }

        // generate corridors using Randomized Prim's algorithm
        int startingRoom = rand() % map.rooms.size();
        map.rooms[startingRoom].connected = true;
        int connectedCount = 1;
        while (connectedCount < map.rooms.size())
        {
            std::vector<std::pair<int, int>> candidates;
            for (size_t i = 0; i < map.rooms.size(); i++)
            {
                int cx = i % 3;
                int cy = i / 3;
                if (map.rooms[i].connected)
                {
                    if (cx - 1 >= 0)
                    {
                        if (map.rooms[cy * 3 + cx - 1].connected == false)
                        {
                            candidates.push_back({i, cy * 3 + cx - 1});
                        }
                    }
                    if (cx + 1 < 3)
                    {
                        if (map.rooms[cy * 3 + cx + 1].connected == false)
                        {
                            candidates.push_back({i, cy * 3 + cx + 1});
                        }
                    }
                    if (cy - 1 >= 0)
                    {
                        if (map.rooms[(cy - 1) * 3 + cx].connected == false)
                        {
                            candidates.push_back({i, i - 3});
                        }
                    }
                    if (cy + 1 < 3)
                    {
                        if (map.rooms[(cy + 1) * 3 + cx].connected == false)
                        {
                            candidates.push_back({i, i + 3});
                        }
                    }
                }
            }
            std::pair<int, int> pickedPair = candidates[rand() % candidates.size()];
            map.rooms[pickedPair.second].connected = true;
            connectedCount++;
            connectRooms(map, pickedPair.first, pickedPair.second);
            map.generateWalls();
        }
    }

    void connectRooms(DungeonMap& map, int roomAindex, int roomBindex)
    {
        if (roomAindex > roomBindex)
            std::swap(roomAindex, roomBindex);
        Room& a = map.rooms[roomAindex];
        Room& b = map.rooms[roomBindex];
        int doorAx, doorAy, doorBx, doorBy;

        if (roomBindex - roomAindex == 1) // horizontal
        {
            doorAx = a.exists ? (a.x + a.w) : a.x;
            doorAy = a.exists ? (a.y + rand() % a.h) : a.y;
            doorBx = b.exists ? (b.x - 1) : b.x;
            doorBy = b.exists ? (b.y + rand() % b.h) : b.y;

            int turnX = (doorAx + 1) + rand() % (doorBx - doorAx - 1);

            for (int x = doorAx; x <= turnX; x++)
                map.setTile(x, doorAy, Tile::Corridor);
            for (int y = std::min(doorAy, doorBy); y <= std::max(doorAy, doorBy); y++)
                map.setTile(turnX, y, Tile::Corridor);
            for (int x = turnX; x <= doorBx; x++)
                map.setTile(x, doorBy, Tile::Corridor);
        }
        else if (roomBindex - roomAindex == 3) // vertical
        {
            doorAx = a.exists ? (a.x + rand() % a.w) : a.x;
            doorAy = a.exists ? (a.y + a.h) : a.y;
            doorBx = b.exists ? (b.x + rand() % b.w) : b.x;
            doorBy = b.exists ? (b.y - 1) : b.y;

            int turnY = (doorAy + 1) + rand() % (doorBy - doorAy - 1);

            for (int y = doorAy; y <= turnY; ++y)
                map.setTile(doorAx, y, Tile::Corridor);
            for (int x = std::min(doorAx, doorBx); x <= std::max(doorAx, doorBx); x++)
                map.setTile(x, turnY, Tile::Corridor);
            for (int y = turnY; y <= doorBy; ++y)
                map.setTile(doorBx, y, Tile::Corridor);
        }

        if (a.exists)
            map.setTile(doorAx, doorAy, Tile::Door);
        if (b.exists)
            map.setTile(doorBx, doorBy, Tile::Door);
    }
};

#endif

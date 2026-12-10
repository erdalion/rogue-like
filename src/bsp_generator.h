#ifndef BSP_GENERATOR_H
#define BSP_GENERATOR_H

#include "map.h"

#include <memory>
#include <optional>
#include <algorithm>
#include <cstdlib>

class BSPNode
{
public:
    int x, y, w, h;
    // x, y counted from top left
    std::unique_ptr<BSPNode> left = nullptr;
    std::unique_ptr<BSPNode> right = nullptr;
    std::optional<Room> room = std::nullopt;

    BSPNode(int x, int y, int w, int h) : x(x), y(y), w(w), h(h) {}

    bool isLeaf() const { return !left && !right; }

    bool split(int minSize, int depth)
    {
        if (!isLeaf() || depth <= 0)
            return false;

        bool splitH = (rand() % 2 == 0);
        if (w > h && (float)w / h >= 1.25f)
            splitH = false;
        else if (h > w && (float)h / w >= 1.25f)
            splitH = true;

        int maxSplit = (splitH ? h : w) - minSize;
        if (maxSplit <= minSize)
            return false;

        int splitPos = minSize + rand() % (maxSplit - minSize + 1);

        if (splitH)
        {
            left = std::make_unique<BSPNode>(x, y, w, splitPos);
            right = std::make_unique<BSPNode>(x, y + splitPos, w, h - splitPos);
        }
        else
        {
            left = std::make_unique<BSPNode>(x, y, splitPos, h);
            right = std::make_unique<BSPNode>(x + splitPos, y, w - splitPos, h);
        }

        left->split(minSize, depth - 1);
        right->split(minSize, depth - 1);
        return true;
    }
};

class BSPGenerator
{
public:
    void generate(DungeonMap& map)
    {
        std::fill(map.tiles.begin(), map.tiles.end(), Tile::Void);
        map.rooms.clear();

        auto root = std::make_unique<BSPNode>(1, 1, map.height - 2, map.width - 2);
        root->split(12, 4);

        createRooms(map, root.get());
        map.generateWalls();
    }

    void createRooms(DungeonMap& map, BSPNode* node)
    {
        if (node == nullptr) return;

        if (node->isLeaf())
        {
            Room r;
            r.exists = true;

            int maxWitdh = node->w - 2 * map.margin;
            int maxHeight = node->h - 2 * map.margin;

            r.w = 4 + rand() % (maxWitdh - 4 + 1);
            r.h = 4 + rand() % (maxHeight - 4 + 1);

            r.x = node->x + map.margin + rand() % (node->w - r.w - 2 * map.margin + 1);
            r.y = node->y + map.margin + rand() % (node->h - r.h - 2 * map.margin + 1);

            node->room = r;
            map.rooms.push_back(r);
            for (size_t i = r.y; i < r.y + r.h; i++)
            {
                for (size_t j = r.x; j < r.x + r.w; j++)
                {
                    map.setTile(i, j, Tile::Floor);
                }
            }
        }
        else
        {
            createRooms(map, node->left.get());
            createRooms(map, node->right.get());
        }
    }
};

#endif

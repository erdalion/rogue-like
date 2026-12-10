#ifndef ROOM_H
#define ROOM_H

struct Room
{
    int x = 0, y = 0, w = 0, h = 0;
    bool exists = false;
    bool connected = false;

    int centerX() const { return x + w / 2; }
    int centerY() const { return y + h / 2; }
};

#endif

#pragma once

struct Position {
    int x;
    int y;
};

bool operator==(const Position& p1, const Position& p2);
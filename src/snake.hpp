#pragma once
#include <vector>
#include "position.hpp"

enum Direction{
    HAUT,
    BAS,
    GAUCHE,
    DROITE
};
struct Snake{
    std::vector<Position> body;
    Direction direction;
    int score;
};
void initSnake(Snake& s,int xDepart,int yDepart,int taille);
Position prochaineTete(const Snake& s);
void deplacerSnake(Snake& s, bool mange);
void changerDirection(Snake& s, Direction d);
bool collisionCorps(const Snake& s);
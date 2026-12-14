#pragma once
#include "position.hpp"
#include "plateau.hpp"
#include "snake.hpp"

bool estMur(const Plateau& plateau, const Position& pos);

void draw(const Plateau& plateau, const Snake& snake, const Position& nourriture);
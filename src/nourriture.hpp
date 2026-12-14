#pragma once
#include "position.hpp"
#include "plateau.hpp"
#include "snake.hpp"

bool surSerpent(const Snake& snake, const Position& pos);
Position spawn_food(const Plateau& plateau, const Snake& snake);
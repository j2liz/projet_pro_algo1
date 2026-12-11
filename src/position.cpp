#include "position.hpp"

// on vérifie si deux cases ont les mêmes coordonnées sur la grille
bool operator==(const Position& p1, const Position& p2) {
    return (p1.x == p2.x) && (p1.y == p2.y);
}
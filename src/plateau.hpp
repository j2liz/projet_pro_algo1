#pragma once
#include <vector>
#include "position.hpp"

struct Plateau{
    int width=20;
    int height =20;
    std::vector<Position>  bordures;
    void construireMurs();
    bool estMur(const Position& cible) const;
};

Plateau creerPlateauNiveau(int niveau);

Plateau creerPlateauChoisi(int tailleChoix,int niveau);
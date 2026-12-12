#include "snake.hpp"

void initSnake(Snake& s,int xDepart,int yDepart,int taille){
    s.body.clear();
    s.direction = DROITE;
    s.score = 0;
    int x = xDepart;
    for (int i = 0;i< taille;i++){
        Position p = {x, yDepart};
        s.body.push_back(p);
        x--;
    }
}
Position prochaineTete(const Snake& s){
    Position p = s.body[0];
    if (s.direction == HAUT) p.y--;
    if (s.direction == BAS) p.y++;
    if (s.direction ==GAUCHE) p.x--;
    if (s.direction == DROITE) p.x++;
    return p;
}

void deplacerSnake(Snake& s, bool mange){
    Position nouvelleTete = prochaineTete(s);
    s.body.insert(s.body.begin(), nouvelleTete); // on garde la queue si il mange
    if (!mange){
        s.body.pop_back();
    }
}

void changerDirection(Snake& s, Direction d){
    bool demiTour = (s.direction == HAUT && d == BAS)||
                    (s.direction == BAS && d== HAUT) ||
                    (s.direction == GAUCHE && d == DROITE) ||
                    (s.direction==DROITE && d == GAUCHE);
    if (!demiTour){
        s.direction = d;
}
}

bool collisionCorps(const Snake& s){
    int posIndex = 0;
    for (Position partie : s.body){
        if (posIndex > 0 && partie==s.body[0]) {
            return true;
        }
    posIndex++;
    }
return false;
}
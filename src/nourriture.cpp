#include "nourriture.hpp"
#include "random.hpp"

bool surSerpent(const Snake& snake, const Position& pos){
    for (int i = 0; i < (int)snake.body.size(); i++){
        if (snake.body[i]== pos) {
            return true;
        }
}

    return false;
}

Position spawn_food(const Plateau& plateau, const Snake& snake){
    bool valide = false;
    Position pos = {0, 0};

    while (!valide){
        int posX = random_int(1, plateau.width- 2);
        int posY = random_int(1, plateau.height- 2);
        pos = {posX, posY};
        valide = !plateau.estMur(pos) && !surSerpent(snake, pos);
    }
    return pos;
}
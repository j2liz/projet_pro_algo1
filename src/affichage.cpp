#include "affichage.hpp"
#include <iostream>

bool estMur(const Plateau& plateau, const Position& pos){
    if (pos.x <= 0 || pos.x >= plateau.width-1 || pos.y <= 0|| pos.y >= plateau.height-1) {
        return true;

}
    for (int i = 0; i< (int)plateau.bordures.size(); i++){
        if (plateau.bordures[i]== pos) {
            return true;
        }
    }
    return false;
}

void draw(const Plateau& plateau, const Snake& snake, const Position& nourriture){
    for (int y = 0; y < plateau.height; y++) {
        for (int x = 0; x < plateau.width; x++) {
            Position pos = {x, y};
            if (estMur(plateau, pos)){
                std::cout << '#';
            } else if (snake.body[0]== pos){
                std::cout << 'O';
        } else{
                bool estCorps = false;
                for (int i = 1; i < (int)snake.body.size(); i++){
                    if (snake.body[i] == pos) {
                        estCorps = true;
                        break;
                    }
                }

                if (estCorps) {
                    std::cout<< 'o';
                } else if (nourriture == pos){
                    std::cout<< '.';
                } else {
                    std::cout << ' ';
                }
            }
        }
        std::cout << '\n';
    }
}
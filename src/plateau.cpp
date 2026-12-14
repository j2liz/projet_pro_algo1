#include <string>
#include <vector>
#include "plateau.hpp"
#include "position.hpp"

Plateau creerPlateauNiveau(int niveau){
    return creerPlateauChoisi(2,niveau);
}
Plateau creerPlateauChoisi(int tailleChoix, int niveau){
    Plateau p;
    std::vector<std::string>grille;

    switch (tailleChoix){
        case 1:
            if (niveau == 2){
                grille ={
                    "###############",
                    "#              #",
                    "#              #",
                    "#   ###        #",
                    "#              #",
                    "#              #",
                    "#              #",
                    "#              #",
                    "#              #",
                    "#              #",
                    "#   ### ###   #",
                    "#             #",
                    "#             #",
                    "#             #",
                    "###############"
                };
            } else if (niveau== 3){
                grille =  {
                    "###############",
                    "#   #     #   #",
                    "#   #     #   #",
                    "#   ### ###   #",
                    "#             #",
                    "#             #",
                    "#             #",
                    "#             #",
                    "#             #",
                    "#    #####    #",
                    "#             #",
                    "#   ### ###   #",
                    "#   #     #   #",
                    "#   #     #   #",
                    "###############"
                };
        } else{
                grille ={
                    "###############",
                    "#             #",
                    "#             #",
                    "#             #",
                    "#             #",
                    "#   #######   #",
                    "#             #",
                    "#             #",
                    "#             #",
                    "#   #######   #",
                    "#             #",
                    "#             #",
                    "#             #",
                    "#             #",
                    "###############"
                };
            }
            break;

        case 2:
            if (niveau == 2){
                grille = {
                    "####################",
                    "#                  #",
                    "#     ###  ###     #",
                    "#     #      #     #",
                    "#                  #",
                    "#       ######     #",
                    "#                  #",
                    "#                  #",
                    "#                  #",
                    "#                  #",
                    "#                  #",
                    "#                  #",
                    "#       ######     #",
                    "#                  #",
                    "#            #     #",
                    "#     ###  ###     #",
                    "#                  #",
                    "#                  #",
                    "#                  #",
                    "####################"
                };
            } else if (niveau== 3){
                grille ={
                    "####################",
                    "#    #        #    #",
                    "#       ####  #    #",
                    "#    #             #",
                    "#    ###    ###    #",
                    "#                  #",
                    "#      ######      #",
                    "#      #           #",
                    "#      #    ###    #",
                    "#           #      #",
                    "#      ######      #",
                    "#                  #",
                    "#    ###    ###    #",
                    "#    #        #    #",
                    "#    #  ####  #    #",
                    "#             #    #",
                    "#                  #",
                    "#                  #",
                    "#                  #",
                    "####################"
                };
        } else {
                grille ={
                    "####################",
                    "#                  #",
                    "#                  #",
                    "#                  #",
                    "#     ########     #",
                    "#                  #",
                    "#                  #",
                    "#                  #",
                    "#                  #",
                    "#                  #",
                    "#                  #",
                    "#                  #",
                    "#                  #",
                    "#                  #",
                    "#     #######      #",
                    "#                  #",
                    "#                  #",
                    "#                  #",
                    "#                  #",
                    "####################"
                };
            }
            break;

        case 3:
        default:
            if (niveau== 2){
                grille = {
                    "##############################",
                    "#                            #",
                    "#      #####       #####     #",
                    "#      #               #     #",
                    "#                            #",
                    "#            #######         #",
                    "#                            #",
                    "#                            #",
                    "#                            #",
                    "#                            #",
                    "#                            #",
                    "#                            #",
                    "#            ## ####         #",
                    "#                            #",
                    "#      #               #     #",
                    "#      #####       #####     #",
                    "#                            #",
                    "#                            #",
                    "#                            #",
                    "##############################"
                };
            } else if (niveau == 3){
            grille = {
                    "##############################",
                    "#     #                #     #",
                    "#     #    ########    #     #",
                    "#     #                #     #",
                    "#     #####        #####     #",
                    "#                            #",
                    "#        ############        #",
                    "#        #                  #",
                    "#        #     ######       #",
                    "#        #     #            #",
                    "#        #     ######       #",
                    "#        #                  #",
                    "#        ############        #",
                    "#                            #",
                    "#     #####        #####     #",
                    "#     #                #     #",
                    "#     #    ########    #     #",
                    "#     #                #     #",
                    "#                            #",
                    "##############################"
                };
            } else {
            grille = {
                    "##############################",
                    "#                            #",
                    "#                            #",
                    "#                            #",
                    "#        ##############      #",
                    "#                            #",
                    "#                            #",
                    "#                            #",
                    "#                            #",
                    "#                            #",
                    "#                            #",
                    "#                            #",
                    "#                            #",
                    "#                            #",
                    "#        ##############      #",
                    "#                            #",
                    "#                            #",
                    "#                            #",
                    "#                            #",
                    "##############################"
                };
            }
            break;
    }
    p.height = (int)grille.size();
    p.width = (int)grille[0].size();
    p.bordures.clear();

    // recup tous les # (bords + murs)
    for (int y = 0; y < p.height; y++){
        for (int x = 0; x < p.width; x++) {
            if (grille[y][x] == '#') {
                p.bordures.push_back({x, y});
            }
    }
    }

    return p;
}

void Plateau::construireMurs(){
    bordures.clear();
    for (int x = 0; x< width; x++){
        bordures.push_back({x, 0});
        bordures.push_back({x,height - 1});
    }
    for (int y = 1; y < height - 1; y++) {
        bordures.push_back({0, y});
        bordures.push_back({width - 1, y});
}
}

bool Plateau::estMur(const Position& cible)const{
    if (cible.x < 0 || cible.x >= width || cible.y < 0 || cible.y >= height){
        return true;
    }
    for (int i = 0; i< (int)bordures.size(); i++) {
        if (bordures[i] == cible){
            return true;
        }
 }
    return false;
}
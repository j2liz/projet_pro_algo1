#include <chrono>
#include <iostream>
#include <optional>
#include <thread>
#include <terminal_ctrl.hpp>
#include "position.hpp"
#include "plateau.hpp"
#include "snake.hpp"
#include "affichage.hpp"
#include "nourriture.hpp"

int choisirTaille(){
    std::cout << "Bienvenue dans Snake\n";
    std::cout<< "Choisir la taille du plateau :\n";
    std::cout<< "1 : Petit (15x15)\n";
    std::cout<< "2 : Moyen (20x20)\n";
    std::cout<< "3 :Grand (30x20)\n";
    int choix {};
    std::cin >> choix;
    while (std::cin.fail() || choix < 1 || choix >3) {
        std::cin.clear();
        std::cin.ignore(255, '\n');
        std::cout << "invalide. Entrez 1, 2 ou 3 svp :\n";
        std::cin >> choix;
    }

    return choix;
}

int choisirNiveau(){
    std::cout << "Choisissez le level :\n";
    std::cout << "1 : Niveau 1 (debutant)\n";
    std::cout << "2 : Niveau 2 (mid)\n";
    std::cout << "3 : Niveau 3 (hardcore)\n";
    int choix {};
    std::cin >> choix;
    while (std::cin.fail() || choix < 1|| choix > 3) {
        std::cin.clear();
        std::cin.ignore(255, '\n');
        std::cout << "Choix invalide. Entrez 1, 2 ou 3 :\n";
        std::cin >> choix;
    }
    return choix;
}

int choisirVitesse(){
    std::cout << "Choisissez la vitesse :\n";
    std::cout << "1 : Lent\n";
    std::cout << "2 : mid\n";
    std::cout << "3 : Rapide\n";
    int choix {};
    std::cin >> choix;
    while (std::cin.fail() || choix < 1 || choix > 3){
        std::cin.clear();
        std::cin.ignore(255, '\n');
        std::cout << "Choix invalide. Entrez 1, 2 ou 3 :\n";
        std::cin >> choix;
    }

    if (choix == 1){
        return 200;
    } else if (choix == 2){
        return 150;
    } else {
        return 90;
    }
}

int main(){
    int tailleChoix =choisirTaille();
    int niveau= choisirNiveau();
    int delaiMs= choisirVitesse();

    Plateau plateau = creerPlateauChoisi(tailleChoix, niveau);
    Snake snake;
    initSnake(snake, plateau.width / 2, plateau.height / 2, 3);
    Position nourriture = spawn_food(plateau, snake);

    // mode raw pour lire les touches sans entree
    terminal_ctrl::RawModeGuard raw_mode {};
    terminal_ctrl::save_default_attributes();
    terminal_ctrl::set_cursor_visibility(false);
    terminal_ctrl::clear_screen();
    terminal_ctrl::set_cursor_position(1, 1);
    draw(plateau, snake,nourriture);
    std::cout << "Score : " << snake.score << std::flush;
    bool running {true};

    while (running){
        while (std::optional<terminal_ctrl::KeyCode> const key { terminal_ctrl::get_key_non_blocking() }) {
            if (*key == terminal_ctrl::KeyCode::KEY_ESCAPE) {
                running = false;
            } else if (*key == terminal_ctrl::KeyCode::KEY_UP || *key == terminal_ctrl::KeyCode::KEY_z || *key == terminal_ctrl::KeyCode::KEY_Z) {
                changerDirection(snake, HAUT);
            } else if (*key == terminal_ctrl::KeyCode::KEY_DOWN || *key == terminal_ctrl::KeyCode::KEY_s || *key == terminal_ctrl::KeyCode::KEY_S) {
                changerDirection(snake, BAS);
            } else if (*key == terminal_ctrl::KeyCode::KEY_LEFT || *key == terminal_ctrl::KeyCode::KEY_q || *key == terminal_ctrl::KeyCode::KEY_Q) {
                changerDirection(snake, GAUCHE);
            } else if (*key == terminal_ctrl::KeyCode::KEY_RIGHT || *key == terminal_ctrl::KeyCode::KEY_d || *key == terminal_ctrl::KeyCode::KEY_D) {
                changerDirection(snake, DROITE);
            }
        }
        if (!running){
            break;
        }

        Position oldHead {snake.body[0]};
        Position oldTail {snake.body.back()};
        bool mange {false};
        if (prochaineTete(snake) == nourriture){
            mange = true;
        }

        deplacerSnake(snake, mange);

        // verif avant d'afficher
        if (estMur(plateau, snake.body[0])|| collisionCorps(snake)){
            running = false;
            break;
        }
        if (!mange){
            terminal_ctrl::set_cursor_position(oldTail.x +1, oldTail.y +1);
            std::cout << ' ';
        }
        terminal_ctrl::set_cursor_position(oldHead.x +1, oldHead.y +1);
        std::cout << 'o';
        terminal_ctrl::set_cursor_position(snake.body[0].x +1, snake.body[0].y + 1);
        std::cout << 'O';
        if (mange){
            snake.score++;
            nourriture = spawn_food(plateau, snake);
            terminal_ctrl::set_cursor_position(nourriture.x +1, nourriture.y +1);
            std::cout << '.';

            terminal_ctrl::set_cursor_position(1, plateau.height + 1);
            std::cout << "Score : " << snake.score << " ";
        }
        std::cout << std::flush;
        std::this_thread::sleep_for(std::chrono::milliseconds(delaiMs));
    }

    terminal_ctrl::restore_default_attributes();
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();

    std::cout << "Perdu... Score : " << snake.score << '\n';
    std::cout << "Appuyez sur une touche pour quitter\n";
    terminal_ctrl::get_key_blocking();
}
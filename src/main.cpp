#include <chrono>
#include <iostream>
#include <optional>
#include <thread>
#include <terminal_ctrl.hpp>
#include "position.hpp"
#include "snake.hpp"

int main() {
    Snake snake;
    initSnake(snake, 10, 10, 3);

    terminal_ctrl::RawModeGuard raw_mode {};
    terminal_ctrl::save_default_attributes();
    terminal_ctrl::set_cursor_visibility(false);
    terminal_ctrl::clear_screen();

    bool running {true};
    while (running) {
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
        if (!running) break;

        deplacerSnake(snake, false);
        terminal_ctrl::set_cursor_position(snake.body[0].x + 1, snake.body[0].y + 1);
        std::cout << 'O' << std::flush;
        std::this_thread::sleep_for(std::chrono::milliseconds(150));
    }

    terminal_ctrl::restore_default_attributes();
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();
    return 0;
}

#pragma once
// Console UI for Numerical Tic-Tac-Toe (needed so main.cpp can build).
// NOTE: this is member 4's part in the work table - if member 4 has their own
// version, use theirs and keep the same class name (NumConsoleUI).

#include "BoardGame_Framework.h"
#include "Numerical.h"
#include <array>
#include <iostream>
#include <limits>
#include <memory>

class NumConsoleUI : public bgf::ConsoleUI<int> {
public:
    NumConsoleUI() : bgf::ConsoleUI<int>(2) {}

    // Empty cells (0) are shown as '.' instead of 0
    void display_board_matrix(const std::vector<std::vector<int>>& m) const override {
        std::cout << "\n     0   1   2\n   -------------\n";
        for (int i = 0; i < 3; ++i) {
            std::cout << " " << i << " |";
            for (int j = 0; j < 3; ++j) {
                if (m[i][j] == 0) std::cout << " . |";
                else              std::cout << " " << m[i][j] << " |";
            }
            std::cout << "\n   -------------\n";
        }
        std::cout << std::endl;
    }

    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override {
        std::array<std::shared_ptr<bgf::Player<int>>, 2> players;
        for (int i = 0; i < 2; ++i) {
            std::string label = (i == 0) ? "Player 1 (odd numbers)" : "Player 2 (even numbers)";
            std::string name = prompt_player_name(label);
            bgf::PlayerType type = prompt_player_type(label);
            int symbol = i + 1;  // 1 = odd player, 2 = even player

            if (type == bgf::PlayerType::HUMAN)
                players[i] = std::make_shared<bgf::Player<int>>(name, symbol, type);
            else {
                if (type == bgf::PlayerType::AI)
                    std::cout << "Smart AI is not available yet, using Random Computer.\n";
                players[i] = std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
            }
        }
        return players;
    }

    std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override {
        std::cout << player.get_name() << ", enter: row column number : ";
        int x, y, n;
        if (!(std::cin >> x >> y >> n)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }
        return bgf::Move<int>(x, y, n);
    }
};

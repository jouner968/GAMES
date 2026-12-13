#pragma once

#include "BoardGame_Framework.h"

#include <random>
#include <string>
#include <vector>

// ==========================================
// FourByFourBoard
// ==========================================
class FourByFourBoard : public bgf::Board<char> {
private:
    const char EMPTY = ' ';

    bool has_three_in_line(char symbol) const;

public:
    FourByFourBoard();

    bool update_board(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;

    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// ==========================================
// FourByFourRandomPlayer
// ==========================================
class FourByFourRandomPlayer : public bgf::Player<char> {
private:
    std::mt19937 rng{ std::random_device{}() };

public:
    FourByFourRandomPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

// ==========================================
// FourByFourUI
// ==========================================
class FourByFourUI : public bgf::ConsoleUI<char> {
public:
    FourByFourUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
        setup_players() override;

    std::optional<bgf::Move<char>>
        get_human_move(const bgf::Player<char>& player) override;
};

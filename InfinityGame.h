#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <deque>
#include <memory>
#include <optional>
#include <utility>
#include <vector>

// Infinity Tic-Tac-Toe (3x3):
// At most 6 marks stay on the board (3 per player).
// From the 7th move on, the oldest mark is removed after the turn (unless that move just won).
class InfinityBoard : public bgf::Board<char> {
public:
    static constexpr char BLANK = ' ';
    static constexpr int MAX_MARKS = 6;

private:
    std::deque<std::pair<int, int>> placed; // queue of active marks the oldest is at the front

    bool has_line(char symbol) const;

public:
    InfinityBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    // It shows the oldest mark in lowercase when 6 marks are on the board.
    std::vector<std::vector<char>> get_display_matrix() const override;

    int marks_on_board() const { return static_cast<int>(placed.size()); }
};

class InfinityConsoleUI : public bgf::ConsoleUI<char> {
private:
    std::shared_ptr<bgf::Player<char>> make_player(const std::string& label, char symbol);

public:
    InfinityConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

void play_infinity();
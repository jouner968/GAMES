#pragma once
// Game #6: Diamond Tic-Tac-Toe.
// A 5x5 grid where only the 13 cells that form a diamond are playable
// (rows of 1, 3, 5, 3 and 1 cells). Players take turns placing X or O.
// A player wins by having, at the same time, a line of THREE and a line of FOUR
// of his own marks, in two different directions (they can share one mark).

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

// ---------------------------------------------------------------- Board (rules)
class DiamondBoard : public bgf::Board<char> {
private:
    static constexpr int SIZE = 5;
    static constexpr char BLANK = '.';     // empty playable cell
    static constexpr char OUTSIDE = ' ';   // cell that is not part of the diamond

    // The ONLY place that defines the shape: a cell is playable when its
    // distance from the centre (2,2) is at most 2 -> 1,3,5,3,1 cells per row.
    static bool is_diamond_cell(int x, int y);

    // true if 'len' consecutive cells starting anywhere in direction (dx,dy)
    // all hold 'sym'
    bool has_run(char sym, int len, int dx, int dy) const;

public:
    DiamondBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// ---------------------------------------------------------------- Console UI
class DiamondConsoleUI : public bgf::ConsoleUI<char> {
public:
    DiamondConsoleUI();

    // draws the board as a diamond
    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

// ---------------------------------------------------------------- Launcher
// Called from the main menu in main.cpp.
void play_diamond();

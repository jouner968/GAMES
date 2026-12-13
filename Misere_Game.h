#pragma once
// Game #5: Misere (Inverse) Tic-Tac-Toe.
// Same 3x3 board as X-O, but a player who completes three of his own marks in a
// row, column or diagonal LOSES. A full board with no such line is a draw.

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

// ---------------------------------------------------------------- Board (rules)
class MisereBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

    // true if 'sym' fills any row, column or diagonal
    bool has_line(char sym) const;

public:
    MisereBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;

    // Nobody "wins" by making a line in this game, so is_win is always false.
    // The loser is reported through is_lose (the engine then names the opponent).
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// ---------------------------------------------------------------- Console UI
class MisereConsoleUI : public bgf::ConsoleUI<char> {
public:
    MisereConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

// ---------------------------------------------------------------- Launcher
// Called from the main menu in main.cpp.
void play_misere();

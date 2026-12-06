#pragma once
// Numerical Tic-Tac-Toe board (Game #9).
// Player 1 uses odd numbers (1,3,5,7,9), Player 2 uses even numbers (2,4,6,8).
// Each number can be used once. A line (row/col/diagonal) summing to 15 wins.

#include "BoardGame_Framework.h"
#include <vector>

class NumBoard : public bgf::Board<int> {
private:
    static constexpr int BLANK = 0;               // empty cell
    std::vector<int> player1_choices = { 1, 3, 5, 7, 9 };  // unused odd numbers
    std::vector<int> player2_choices = { 2, 4, 6, 8 };     // unused even numbers

    // true if the 3 cells are all filled and add up to exactly 15
    bool line_sums_to_15(int x1, int y1, int x2, int y2, int x3, int y3) const;

public:
    NumBoard();

    bool update_board(const bgf::Move<int>& move) override;
    bool undo_move(const bgf::Move<int>& move) override;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;
    std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override;

    // numbers still available for the player whose turn it is (used by the UI)
    const std::vector<int>& available_numbers() const {
        return (n_moves % 2 == 0) ? player1_choices : player2_choices;
    }
};


#pragma once

#include "BoardGame_Framework.h"
#include <vector>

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

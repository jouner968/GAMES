#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
using namespace std;

class NumBoard : public bgf::Board<int>{
private:
    static constexpr int BLANK = ' ';
    vector<int>player1_choices = { 1 , 3 , 5 , 7 , 9};
    vector<int>player2_choices = { 2 , 4 , 6 , 8};

public:
    NumBoard();

    bool update_board(const bgf::Move<int>& move) override;
    bool undo_move(const bgf::Move<int>& move) override;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;

    vector<bgf::Move<int>> get_valid_moves(int symbol) const override;

};
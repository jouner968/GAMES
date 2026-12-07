#pragma once
#include "BoardGame_Framework.h"
#include<memory>
#include<vector>

//3x3 board store real symblos (X & O) but shows players a hidden mark instead
class MemoryBoard :public bgf ::Board<char>{
private :
    //empty cell
    static constexpr char BLANK = ' ';

    //what player see in place of any X or O
    static constexpr char HIDDEN = '?';

    public :
    MemoryBoard();

    bool update_board(const bgf::Move<char> &move) override;
    bool undo_move(const bgf::Move<char> &move) override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;


    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    //return board how the player should see it
    std::vector<std::vector<char>> get_display_matrix() const override;
};



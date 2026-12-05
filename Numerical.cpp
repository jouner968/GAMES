#include "Numerical.h"
#include <limits>
#include <algorithm>
#include <iostream>
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

using namespace std;

NumBoard::NumBoard()
    : bgf::Board<int>(3, 3, BLANK){
}

bool NumBoard::update_board(const bgf::Move<int>& move){
    int x = move.get_x();
    int y = move.get_y();
    int sym = move.get_symbol();

    if(!in_bounds(x,y) || board[x][y] != BLANK || sym<1 || sym>9){
        return false;
    }

    if(n_moves %2 == 0 && sym %2 != 0){
        auto it = std::find(player1_choices.begin(), player1_choices.end(), sym);
        if (it == player1_choices.end()) return false;
        player1_choices.erase(it);
        board[x][y] = sym;
        ++n_moves;
        return true;
    }

    if(n_moves %2 != 0 && sym %2 == 0){
        auto it = std::find(player2_choices.begin(), player2_choices.end(), sym);
        if (it == player2_choices.end()) return false;
        player2_choices.erase(it);
        board[x][y] = sym;
        ++n_moves;
        return true;
    }

    return false;
}

bool NumBoard::undo_move(const bgf::Move<int>& move){
    int x = move.get_x();
    int y = move.get_y();

    if(!in_bounds(x,y) || board[x][y] == BLANK){
        return false;
    }
    int val = board[x][y];
    board[x][y] = BLANK;
    if(val %2 != 0){
        player1_choices.push_back(val);
    }else{
        player2_choices.push_back(val);
    }
    --n_moves;
    return true;
}

bool NumBoard::is_win(const bgf::Player<int>& player) const{
    for(int i=0 ; i<3 ; i++){
        
        if(board[i][0] != BLANK && board[i][1] != BLANK && board[i][2] != BLANK){
            if(board[i][0] + board[i][1] + board[i][2] == 15){
                return true;
            }

        }
        
        if(board[0][i] != BLANK && board[1][i] != BLANK && board[2][i] != BLANK){    
            if(board[0][i] + board[1][i] + board[2][i] == 15){
                return true;
            }
        }
    }

    if(board[0][0] != BLANK && board[1][1] != BLANK && board[2][2] != BLANK){
        if(board[0][0] + board[1][1] + board[2][2] == 15){
            return true;
        }

    }
    
    if(board[0][2] != BLANK && board[1][1] != BLANK && board[2][0] != BLANK){
        if(board[0][2] + board[1][1] + board[2][0] == 15){
            return true;
        }
    }    

    return false;
    
}

bool NumBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}

vector<bgf::Move<int>> NumBoard::get_valid_moves(int symbol) const{
    vector<bgf::Move<int>> moves;

    const vector<int>* ptr = nullptr;
    if(n_moves %2 == 0){
        ptr = &player1_choices;
    }else{
        ptr = &player2_choices;
    }
    const vector<int>& avail_choices = *ptr;

    moves.reserve( (9 - n_moves) * avail_choices.size());

    for(int i = 0 ; i < rows ; ++i){
        for(int j = 0 ; j < columns ; ++j){
            if(board[i][j] == BLANK){
                for(int k : avail_choices){
                    moves.emplace_back( i , j , k);
                }    
            }
        }
    }

    return moves;
}
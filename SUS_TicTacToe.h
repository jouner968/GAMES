#pragma once
 
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

using namespace std;

class SUSBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    int player1 = 0;
    int player2 = 0;

public:
    SUSBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override; // for AI player
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;

    int get_score_s() const { return player1; } // for AI player
    int get_score_u() const { return player2; } // for AI player
    void set_scores(int s, int u) { player1 = s; player2 = u; } // for AI player

    std::unique_ptr<bgf::Board<char>> clone() const override; // for AI player
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override; // for random player
};

class SUSMinimaxPlayer : public bgf::Player<char> { //class for AI player
private:
    char opponent_symbol() const;
    int minimax(SUSBoard& sim_board, bool is_maximizing) const;
    int evaluate(const SUSBoard& b) const;
public:
    SUSMinimaxPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

class SUSConsoleUI : public bgf::ConsoleUI<char> {
public:
    SUSConsoleUI();

    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
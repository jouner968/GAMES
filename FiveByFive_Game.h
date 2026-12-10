#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

// 5x5 Tic-Tac-Toe:
// Players take turns until 24 cells are filled (1 cell left empty).
// the one with the most 3 in a row lines at the end wins.
class FiveByFiveBoard : public bgf::Board<char> {
public:
    static constexpr char BLANK = ' ';
    static constexpr int SIZE = 5;
    static constexpr int MAX_MOVES = 24;

    FiveByFiveBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;

     // The game only ends after move 24, then the scores are compared.
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    int count_sequences(char symbol) const;
    int count_open_pairs(char symbol) const;

    bool is_finished() const { return n_moves >= MAX_MOVES; }
};

// AI player using minimax with alpha-beta pruning.
class FiveByFiveSmartPlayer : public bgf::Player<char> {
private:
    static constexpr int FULL_SEARCH_LIMIT = 10; // search to the end when <= 10 it moves left
    static constexpr int MID_DEPTH = 4;

    char opponent_symbol() const;
    int evaluate(const FiveByFiveBoard& sim) const;
    int minimax(FiveByFiveBoard& sim, int depth, int alpha, int beta, bool maximizing) const;

public:
    FiveByFiveSmartPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

// Handles console Input / Output  and prints the current score below the board.
class FiveByFiveConsoleUI : public bgf::ConsoleUI<char> {
private:
    std::shared_ptr<const FiveByFiveBoard> board_view;

    std::shared_ptr<bgf::Player<char>> make_player(const std::string& label, char symbol);

public:
    explicit FiveByFiveConsoleUI(std::shared_ptr<const FiveByFiveBoard> board = nullptr);

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
};

void play_five_by_five();
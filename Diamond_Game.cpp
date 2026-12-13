#include "Diamond_Game.h"
#include <cstdlib>
#include <iostream>
#include <limits>

// ================================================================ DiamondBoard

bool DiamondBoard::is_diamond_cell(int x, int y) {
    return std::abs(x - 2) + std::abs(y - 2) <= 2;
}

DiamondBoard::DiamondBoard() : bgf::Board<char>(SIZE, SIZE, OUTSIDE) {
    for (int i = 0; i < SIZE; ++i)
        for (int j = 0; j < SIZE; ++j)
            if (is_diamond_cell(i, j))
                board[i][j] = BLANK;
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    // Cells outside the diamond hold OUTSIDE, so they are rejected here too.
    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
    if (sym != 'X' && sym != 'O') return false;

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || !is_diamond_cell(x, y) || board[x][y] == BLANK) return false;

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool DiamondBoard::has_run(char sym, int len, int dx, int dy) const {
    for (int x = 0; x < rows; ++x) {
        for (int y = 0; y < columns; ++y) {
            bool ok = true;
            for (int k = 0; k < len && ok; ++k) {
                int cx = x + k * dx;
                int cy = y + k * dy;
                if (!in_bounds(cx, cy) || board[cx][cy] != sym) ok = false;
            }
            if (ok) return true;
        }
    }
    return false;
}

// Win = a run of 3 in one direction AND a run of 4 in a DIFFERENT direction.
// Two different straight lines can cross in at most one cell, so the
// "share at most one mark" rule is automatic.
bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    const int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };  // row, column, diagonal, anti-diagonal
    char s = player.get_symbol();

    for (int a = 0; a < 4; ++a) {
        if (!has_run(s, 3, dirs[a][0], dirs[a][1])) continue;
        for (int b = 0; b < 4; ++b) {
            if (b == a) continue;
            if (has_run(s, 4, dirs[b][0], dirs[b][1])) return true;
        }
    }
    return false;
}

// All 13 diamond cells are used and nobody has won.
bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 13 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == BLANK)
                moves.emplace_back(i, j, symbol);
    return moves;
}

// ================================================================ DiamondConsoleUI

DiamondConsoleUI::DiamondConsoleUI() : bgf::ConsoleUI<char>(3) {}

// Every cell takes 4 characters, cells outside the diamond are left blank,
// so the playable cells line up as a diamond.
void DiamondConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& m) const {
    std::cout << "\n      0   1   2   3   4\n";
    for (int i = 0; i < static_cast<int>(m.size()); ++i) {
        std::cout << "  " << i << " ";
        for (int j = 0; j < static_cast<int>(m[i].size()); ++j) {
            if (m[i][j] == ' ') std::cout << "    ";
            else                std::cout << "[" << m[i][j] << "] ";
        }
        std::cout << "\n";
    }
    std::cout << std::endl;
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    std::cout << "\n=== DIAMOND TIC-TAC-TOE ===\n"
              << "Win by having a line of 3 AND a line of 4 of your marks at the same time,\n"
              << "in two different directions (they may share one mark).\n"
              << "Enter moves as: row column (only the cells shown can be used)\n\n";

    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    const char symbols[2] = { 'X', 'O' };

    for (int i = 0; i < 2; ++i) {
        std::string label = std::string("Player ") + symbols[i];
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::HUMAN) {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], type);
        } else {
            if (type == bgf::PlayerType::AI)
                std::cout << "Smart AI is not available yet, using Random Computer.\n";
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        }
    }
    return players;
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column: ";
    int x, y;
    if (!(std::cin >> x >> y)) {                 // text instead of numbers
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;                     // the engine prints "Invalid move"
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}

// ================================================================ Launcher

void play_diamond() {
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

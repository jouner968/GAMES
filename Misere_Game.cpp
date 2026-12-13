#include "Misere_Game.h"
#include <iostream>
#include <limits>

// ================================================================ MisereBoard

MisereBoard::MisereBoard() : bgf::Board<char>(3, 3, BLANK) {}

bool MisereBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    // reject: outside the board, cell already used, or a symbol other than X / O
    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
    if (sym != 'X' && sym != 'O') return false;

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool MisereBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == BLANK) return false;

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool MisereBoard::has_line(char s) const {
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s) return true; // row
        if (board[0][i] == s && board[1][i] == s && board[2][i] == s) return true; // column
    }
    if (board[0][0] == s && board[1][1] == s && board[2][2] == s) return true;     // diagonal
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s) return true;     // anti-diagonal
    return false;
}

// Making a line is never a win in Misere.
bool MisereBoard::is_win(const bgf::Player<char>&) const {
    return false;
}

// The player who just completed three of his own marks loses.
bool MisereBoard::is_lose(const bgf::Player<char>& player) const {
    return has_line(player.get_symbol());
}

// Full board and the player has not lost -> draw.
// (GameEngine checks is_lose first, so a 9th move that makes a line is a loss.)
bool MisereBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_lose(player);
}

std::unique_ptr<bgf::Board<char>> MisereBoard::clone() const {
    return std::make_unique<MisereBoard>(*this);
}

// Every empty cell is a valid move (this makes RandomPlayer work).
std::vector<bgf::Move<char>> MisereBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == BLANK)
                moves.emplace_back(i, j, symbol);
    return moves;
}

// ================================================================ MisereConsoleUI

MisereConsoleUI::MisereConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MisereConsoleUI::setup_players() {
    std::cout << "\n=== MISERE TIC-TAC-TOE ===\n"
              << "Do NOT make three of your own marks in a line. If you do, you lose!\n"
              << "Enter moves as: row column (0 to 2)\n\n";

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

std::optional<bgf::Move<char>> MisereConsoleUI::get_human_move(const bgf::Player<char>& player) {
    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0 to 2): ";
    int x, y;
    if (!(std::cin >> x >> y)) {                 // text instead of numbers
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;                     // the engine prints "Invalid move"
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}

// ================================================================ Launcher

void play_misere() {
    auto ui = std::make_shared<MisereConsoleUI>();
    auto board = std::make_shared<MisereBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

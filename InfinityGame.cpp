#include "InfinityGame.h"
#include <cctype>
#include <iostream>
#include <limits>

// --- InfinityBoard ---

InfinityBoard::InfinityBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool InfinityBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (sym == BLANK || !in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    placed.emplace_back(x, y);
    n_moves++;

    // It remove the oldest mark once we pass 6, unless this move just won the game.
    if (static_cast<int>(placed.size()) > MAX_MARKS && !has_line(sym)) {
        auto oldest = placed.front();
        placed.pop_front();
        board[oldest.first][oldest.second] = BLANK;
    }
    return true;
}

bool InfinityBoard::has_line(char s) const {
    for (int i = 0; i < 3; i++) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true;
        }
    }
    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
           (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

bool InfinityBoard::is_win(const bgf::Player<char>& player) const {
    return has_line(player.get_symbol());
}

//The marks keep disappearing, so the board never permanently fills up.
bool InfinityBoard::is_draw(const bgf::Player<char>&) const {
    return false;
}

std::unique_ptr<bgf::Board<char>> InfinityBoard::clone() const {
    return std::make_unique<InfinityBoard>(*this);
}

std::vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// Lowercase the oldest mark when 6 are on the board so players know what vanishes next.
std::vector<std::vector<char>> InfinityBoard::get_display_matrix() const {
    auto display = board;
    if (static_cast<int>(placed.size()) == MAX_MARKS) {
        auto oldest = placed.front();
        char& cell = display[oldest.first][oldest.second];
        cell = static_cast<char>(std::tolower(static_cast<unsigned char>(cell)));
    }
    return display;
}

// --- Console UI ---

InfinityConsoleUI::InfinityConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::shared_ptr<bgf::Player<char>> InfinityConsoleUI::make_player(const std::string& label, char symbol) {
    std::string name = prompt_player_name(label);
    bgf::PlayerType type = prompt_player_type(label);

    if (type == bgf::PlayerType::RANDOM) {
        return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
    }
    if (type == bgf::PlayerType::AI) {
        display_message("Smart AI is not available in this game. Using a random computer.");
        return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
    }
    return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> InfinityConsoleUI::setup_players() {
    return {
        make_player("Player X", 'X'),
        make_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> InfinityConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        if (std::cin.eof()) return std::nullopt;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter two numbers from 0 to 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}

void play_infinity() {
    auto ui = std::make_shared<InfinityConsoleUI>();
    auto board = std::make_shared<InfinityBoard>();
    auto players = ui->setup_players();

    ui->display_message("\nInfinity Tic-Tac-Toe: only 3 marks per player stay on the board.");
    ui->display_message("A lowercase letter is the oldest mark. It disappears after the next move.");

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
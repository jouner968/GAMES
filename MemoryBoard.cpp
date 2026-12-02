#include "MemoryBoard.h"
// ==================== MemoryBoard ====================


//empty 3x3 board
MemoryBoard::MemoryBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

//checks the move is inside board and the cell is empty &stores symbol
bool MemoryBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

//empty the cell to take a move back

bool MemoryBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }
    board[x][y] = BLANK;
    --n_moves;
    return true;
}

//check rows , columns , diagonal using real symbols
bool MemoryBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true;
            }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
        (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}
// board is full , there is no player has win
bool MemoryBoard::is_draw(const bgf::Player<char>& player) const {
     if (n_moves<9) {
        return false;
    }
    char opp_sym = (player.get_symbol() == 'X') ? 'O' : 'X';
    bgf::Player<char> opponent("Opponent", opp_sym, bgf::PlayerType::HUMAN);

    return !is_win(player) && !is_win(opponent);
}
//full copy of the board
std::unique_ptr<bgf::Board<char>> MemoryBoard::clone() const {
    return std::make_unique<MemoryBoard>(*this);
}

std::vector<bgf::Move<char>> MemoryBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

//make a copy of the board , every cell in it that isn't empty is replaced with hidden
//real board didn't change

std::vector<std::vector<char>> MemoryBoard::get_display_matrix() const {
    std::vector<std::vector<char>> display = board;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (display[i][j] != BLANK) {
                display[i][j] = HIDDEN;
            }
        }
    }
    return display;
}

#include "Numerical.h"
#include <algorithm>

NumBoard::NumBoard() : bgf::Board<int>(3, 3, BLANK) {}

bool NumBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK || sym < 1 || sym > 9)
        return false;

    // Player 1 (even n_moves) must use odd numbers, Player 2 must use even numbers
    bool p1_turn = (n_moves % 2 == 0);
    if (p1_turn != (sym % 2 != 0))
        return false;

    std::vector<int>& choices = p1_turn ? player1_choices : player2_choices;
    auto it = std::find(choices.begin(), choices.end(), sym);
    if (it == choices.end()) return false;   // number already used

    choices.erase(it);
    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool NumBoard::undo_move(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == BLANK) return false;

    int val = board[x][y];
    board[x][y] = BLANK;
    // give the number back to its owner
    (val % 2 != 0 ? player1_choices : player2_choices).push_back(val);
    --n_moves;
    return true;
}

bool NumBoard::line_sums_to_15(int x1, int y1, int x2, int y2, int x3, int y3) const {
    int a = board[x1][y1], b = board[x2][y2], c = board[x3][y3];
    return a != BLANK && b != BLANK && c != BLANK && a + b + c == 15;
}

// Note: the player parameter is unused; any 15-line belongs to whoever just moved.
bool NumBoard::is_win(const bgf::Player<int>&) const {
    for (int i = 0; i < 3; ++i) {
        if (line_sums_to_15(i, 0, i, 1, i, 2)) return true;   // row i
        if (line_sums_to_15(0, i, 1, i, 2, i)) return true;   // column i
    }
    if (line_sums_to_15(0, 0, 1, 1, 2, 2)) return true;       // main diagonal
    if (line_sums_to_15(0, 2, 1, 1, 2, 0)) return true;       // anti diagonal
    return false;
}

bool NumBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::vector<bgf::Move<int>> NumBoard::get_valid_moves(int) const {
    std::vector<bgf::Move<int>> moves;
    const std::vector<int>& avail = available_numbers();
    moves.reserve((9 - n_moves) * avail.size());

    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == BLANK)
                for (int k : avail)
                    moves.emplace_back(i, j, k);
    return moves;
}


#include "FourByFourBoard.h"
#include <cstdlib>

// Constructor
FourByFourBoard::FourByFourBoard()
    : bgf::Board<char>(4, 4, ' ') {

    // Starting position
    board[0][0] = 'O';
    board[0][1] = 'X';
    board[0][2] = 'O';
    board[0][3] = 'X';

    board[3][0] = 'X';
    board[3][1] = 'O';
    board[3][2] = 'X';
    board[3][3] = 'O';
}


// Get all valid moves for a symbol
std::vector<bgf::Move<char>>
FourByFourBoard::get_valid_moves(char symbol) const {

    std::vector<bgf::Move<char>> moves;

    if (symbol != 'X' && symbol != 'O')
        return moves;

    // Four possible directions
    const int dx[] = { -1, 1, 0, 0 };
    const int dy[] = { 0, 0, -1, 1 };

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {

            // Find the player's token
            if (board[i][j] != symbol)
                continue;

            // Check adjacent cells
            for (int d = 0; d < 4; d++) {

                int newX = i + dx[d];
                int newY = j + dy[d];

                if (in_bounds(newX, newY) &&
                    board[newX][newY] == EMPTY) {

                    moves.emplace_back(
                        newX, newY, symbol, i, j
                    );
                }
            }
        }
    }

    return moves;
}


// Update board
bool FourByFourBoard::update_board(
    const bgf::Move<char>& move) {

    char symbol = move.get_symbol();

    if (symbol != 'X' && symbol != 'O')
        return false;

    int x = move.get_x();
    int y = move.get_y();

    // PASS move: no valid moves for this player
    if (x == -1 && y == -1 && !move.has_origin()) {
        return get_valid_moves(symbol).empty();
    }

    // Normal movement must have an origin
    if (!move.has_origin())
        return false;

    auto origin = move.get_origin();

    int fromX = origin->first;
    int fromY = origin->second;

    // Check source and destination bounds
    if (!in_bounds(fromX, fromY) ||
        !in_bounds(x, y))
        return false;

    // Source must contain the player's token
    if (board[fromX][fromY] != symbol)
        return false;

    // Destination must be empty
    if (board[x][y] != EMPTY)
        return false;

    // Movement must be exactly one adjacent cell
    int distance =
        abs(x - fromX) + abs(y - fromY);

    if (distance != 1)
        return false;

    // Move the token
    board[fromX][fromY] = EMPTY;
    board[x][y] = symbol;

    n_moves++;

    return true;
}


// Check if the player has three consecutive tokens
bool FourByFourBoard::has_three_in_line(char symbol) const {

    // Check horizontal lines
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j <= 1; j++) {

            if (board[i][j] == symbol &&
                board[i][j + 1] == symbol &&
                board[i][j + 2] == symbol) {
                return true;
            }
        }
    }

    // Check vertical lines
    for (int j = 0; j < 4; j++) {
        for (int i = 0; i <= 1; i++) {

            if (board[i][j] == symbol &&
                board[i + 1][j] == symbol &&
                board[i + 2][j] == symbol) {
                return true;
            }
        }
    }

    // Check diagonal: top-left to bottom-right
    for (int i = 0; i <= 1; i++) {
        for (int j = 0; j <= 1; j++) {

            if (board[i][j] == symbol &&
                board[i + 1][j + 1] == symbol &&
                board[i + 2][j + 2] == symbol) {
                return true;
            }
        }
    }

    // Check diagonal: top-right to bottom-left
    for (int i = 0; i <= 1; i++) {
        for (int j = 2; j < 4; j++) {

            if (board[i][j] == symbol &&
                board[i + 1][j - 1] == symbol &&
                board[i + 2][j - 2] == symbol) {
                return true;
            }
        }
    }

    return false;
}


// Check winning condition
bool FourByFourBoard::is_win(
    const bgf::Player<char>& player) const {

    return has_three_in_line(player.get_symbol());
}


// Check draw condition
bool FourByFourBoard::is_draw(
    const bgf::Player<char>& player) const {

    bool xHasMoves = !get_valid_moves('X').empty();
    bool oHasMoves = !get_valid_moves('O').empty();

    return !xHasMoves && !oHasMoves;
}

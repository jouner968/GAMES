#include "FourByFour.h"

#include <cstdlib>
#include <iostream>
#include <limits>
#include <memory>

// ==========================================
// FourByFourBoard
// ==========================================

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

// ==========================================
// FourByFourRandomPlayer
// ==========================================

FourByFourRandomPlayer::FourByFourRandomPlayer(
    std::string name,
    char symbol
)
    : bgf::Player<char>(
        name, symbol, bgf::PlayerType::RANDOM
    ) {
}

std::optional<bgf::Move<char>>
FourByFourRandomPlayer::choose_move() {

    const auto* board =
        dynamic_cast<const FourByFourBoard*>(
            this->get_board_ptr()
        );

    if (!board)
        return std::nullopt;

    // Get all legal moves for this player
    auto moves = board->get_valid_moves(this->get_symbol());

    // No legal moves: pass the turn
    if (moves.empty()) {
        return bgf::Move<char>(
            -1, -1, this->get_symbol()
        );
    }

    // Choose a random legal move
    std::uniform_int_distribution<int> dist(
        0, static_cast<int>(moves.size()) - 1
    );

    return moves[dist(rng)];
}

// ==========================================
// FourByFourUI
// ==========================================

FourByFourUI::FourByFourUI()
    : bgf::ConsoleUI<char>(4) {
}

// Setup Players
std::array<std::shared_ptr<bgf::Player<char>>, 2>
FourByFourUI::setup_players() {

    auto create_player = [this](
        const std::string& label,
        char symbol
    ) -> std::shared_ptr<bgf::Player<char>> {

        std::string name = prompt_player_name(label);

        bgf::PlayerType type = prompt_player_type(label);

        // Smart AI will be implemented in Task 6
        while (type == bgf::PlayerType::AI) {

            display_message(
                "Smart AI is not available yet. "
                "Please choose Human or Random."
            );

            type = prompt_player_type(label);
        }

        if (type == bgf::PlayerType::RANDOM) {

            return std::make_shared<FourByFourRandomPlayer>(
                name, symbol
            );
        }

        return std::make_shared<bgf::Player<char>>(
            name,
            symbol,
            bgf::PlayerType::HUMAN
        );
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

// Get Human Move
std::optional<bgf::Move<char>>
FourByFourUI::get_human_move(
    const bgf::Player<char>& player
) {

    const auto* board =
        dynamic_cast<const FourByFourBoard*>(
            player.get_board_ptr()
        );

    if (!board)
        return std::nullopt;

    char symbol = player.get_symbol();

    // Check if the player has any legal moves
    if (board->get_valid_moves(symbol).empty()) {

        display_message(
            player.get_name() +
            " has no valid moves. Turn skipped!"
        );

        return bgf::Move<char>(
            -1, -1, symbol
        );
    }

    int fromX, fromY;
    int toX, toY;

    // Get source position
    std::cout << "\n" << player.get_name()
        << " (" << symbol << ")"
        << ", enter the token position (row column): ";

    while (
        !(std::cin >> fromX >> fromY) ||
        fromX < 0 || fromX > 3 ||
        fromY < 0 || fromY > 3
    ) {

        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );

        std::cout << "Invalid source position. "
            << "Enter row and column (0-3): ";
    }

    // Get destination position
    std::cout << "Enter destination (row column): ";

    while (
        !(std::cin >> toX >> toY) ||
        toX < 0 || toX > 3 ||
        toY < 0 || toY > 3
    ) {

        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );

        std::cout << "Invalid destination. "
            << "Enter row and column (0-3): ";
    }

    // Create and return the move
    return bgf::Move<char>(
        toX,
        toY,
        symbol,
        fromX,
        fromY
    );
}

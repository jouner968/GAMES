#include "Pyramid.h"

#include <iostream>
#include <limits>

// ==========================================
// PyramidBoard
// ==========================================

PyramidBoard::PyramidBoard()
    : bgf::Board<char>(3, 5, EMPTY) {
}

// Only 9 positions belong to the pyramid.
bool PyramidBoard::is_valid_cell(int row, int col) const {
    if (!in_bounds(row, col))
        return false;

    if (row == 0)
        return col == 2;

    if (row == 1)
        return col >= 1 && col <= 3;

    if (row == 2)
        return col >= 0 && col <= 4;

    return false;
}

// Return all empty positions that can receive a mark.
std::vector<bgf::Move<char>>
PyramidBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    if (symbol != 'X' && symbol != 'O')
        return moves;

    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < columns; ++col) {
            if (is_valid_cell(row, col) && board[row][col] == EMPTY) {
                moves.emplace_back(row, col, symbol);
            }
        }
    }

    return moves;
}

// Place one mark in an empty pyramid cell.
bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    const int row = move.get_x();
    const int col = move.get_y();
    const char symbol = move.get_symbol();

    if (symbol != 'X' && symbol != 'O')
        return false;

    if (!is_valid_cell(row, col))
        return false;

    if (board[row][col] != EMPTY)
        return false;

    board[row][col] = symbol;
    ++n_moves;

    return true;
}

// Check every possible straight line of three cells in the pyramid.
bool PyramidBoard::has_three_in_line(char symbol) const {
    // Middle row: (1,1), (1,2), (1,3)
    if (board[1][1] == symbol &&
        board[1][2] == symbol &&
        board[1][3] == symbol) {
        return true;
    }

    // Bottom row: three possible groups of three.
    for (int col = 0; col <= 2; ++col) {
        if (board[2][col] == symbol &&
            board[2][col + 1] == symbol &&
            board[2][col + 2] == symbol) {
            return true;
        }
    }

    // Diagonals from the top cell through the middle row to the base.
    // Left:   (0,2), (1,1), (2,0)
    // Center: (0,2), (1,2), (2,2)
    // Right:  (0,2), (1,3), (2,4)
    for (int middleCol = 1; middleCol <= 3; ++middleCol) {
        const int bottomCol = 2 * middleCol - 2;

        if (board[0][2] == symbol &&
            board[1][middleCol] == symbol &&
            board[2][bottomCol] == symbol) {
            return true;
        }
    }

    return false;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    return has_three_in_line(player.get_symbol());
}

bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
    (void)player;

    // There are exactly 9 playable cells.
    return n_moves == 9;
}

// ==========================================
// PyramidUI
// ==========================================

PyramidUI::PyramidUI()
    : bgf::ConsoleUI<char>(3) {
}

// Print the board in its actual pyramid shape.
// The underlying board is stored as a 3x5 matrix; invalid positions are skipped.
void PyramidUI::display_board_matrix(
    const std::vector<std::vector<char>>& matrix
) const {
    if (matrix.size() != 3 || matrix[0].size() != 5)
        return;

    std::cout << "\n          " << matrix[0][2] << "          (0,2)\n";
    std::cout << "       " << matrix[1][1] << "     "
              << matrix[1][2] << "     " << matrix[1][3]
              << "       (1,1) (1,2) (1,3)\n";
    std::cout << "    " << matrix[2][0] << "     "
              << matrix[2][1] << "     " << matrix[2][2] << "     "
              << matrix[2][3] << "     " << matrix[2][4]
              << "   (2,0) (2,1) (2,2) (2,3) (2,4)\n\n";
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
PyramidUI::setup_players() {
    auto create_player = [this](
        const std::string& label,
        char symbol
    ) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        // Smart AI is reserved for Task 6.
        while (type == bgf::PlayerType::AI) {
            display_message(
                "Smart AI is not available yet. Please choose Human or Random."
            );
            type = prompt_player_type(label);
        }

        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }

        return std::make_shared<bgf::Player<char>>(
            name, symbol, bgf::PlayerType::HUMAN
        );
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>>
PyramidUI::get_human_move(const bgf::Player<char>& player) {
    int row, col;

    std::cout << "\n" << player.get_name()
              << " (" << player.get_symbol() << "), enter row and column: \n"
              << "Top: (0,2)\n"
              << "Middle: (1,1), (1,2), (1,3)\n"
              << "Base: (2,0) to (2,4)\n"
              << "Your move: ";

    while (true) {
        if (std::cin >> row >> col) {
            const auto* board =
                dynamic_cast<const PyramidBoard*>(player.get_board_ptr());

            if (board) {
                auto validMoves = board->get_valid_moves(player.get_symbol());

                for (const auto& move : validMoves) {
                    if (move.get_x() == row && move.get_y() == col) {
                        return bgf::Move<char>(row, col, player.get_symbol());
                    }
                }
            }

            std::cout << "Invalid or occupied position. Try again: ";
        }
        else {
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
            std::cout << "Invalid input. Enter two numbers (row column): ";
        }
    }
}

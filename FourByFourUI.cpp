
#include "FourByFourUI.h"

#include <iostream>
#include <limits>
#include <memory>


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


// ==========================================
// Setup Players
// ==========================================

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


// ==========================================
// Get Human Move
// ==========================================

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

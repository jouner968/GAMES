#include "MemoryUI.h"

#include <iostream>
#include <limits>

MemoryUI::MemoryUI()
    : bgf::ConsoleUI<char>(3) {
}

void MemoryUI::display_rules() const {
    std::cout
        << "\n========== MEMORY TIC-TAC-TOE ==========\n"
        << "1. The game is played on a 3x3 board.\n"
        << "2. Players take turns placing X or O in an empty cell.\n"
        << "3. After a mark is placed, it is hidden and displayed as '?'.\n"
        << "4. Remember the positions of your marks and your opponent's marks.\n"
        << "5. The first player to make three of their marks in a row,\n"
        << "   column, or diagonal wins.\n"
        << "6. If all cells are filled and nobody wins, the game is a draw.\n"
        << "Coordinates: row column (both from 0 to 2).\n"
        << "========================================\n";
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
MemoryUI::setup_players() {

    display_rules();

    auto create_player = [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {

        const std::string name = prompt_player_name(label);

        int choice = 0;

        while (true) {
            std::cout << "\nChoose the type for " << label
                << " (" << symbol << "):\n"
                << "1. Human\n"
                << "2. Random Computer\n"
                << "Enter your choice (1 or 2): ";

            if (std::cin >> choice &&
                (choice == 1 || choice == 2)) {
                break;
            }

            std::cout << "Invalid choice. Please enter 1 or 2.\n";

            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n');
        }

        if (choice == 2) {
            return std::make_shared<bgf::RandomPlayer<char>>(
                name, symbol);
        }

        return std::make_shared<bgf::Player<char>>(
            name, symbol, bgf::PlayerType::HUMAN);
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>>
MemoryUI::get_human_move(const bgf::Player<char>& player) {

    int row = 0;
    int column = 0;

    while (true) {

        std::cout << "\n" << player.get_name()
            << " (" << player.get_symbol()
            << "), enter row and column (0 to 2): ";

        if (std::cin >> row >> column &&
            row >= 0 && row <= 2 &&
            column >= 0 && column <= 2) {

            return bgf::Move<char>(
                row, column, player.get_symbol());
        }

        std::cout << "Invalid input. Enter two integers from 0 to 2.\n";

        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n');
    }
}
#include <optional>
#include "BoardGame_Framework.h"
#include "Numerical.h"
#include "Numerical_UI.h"
#include "MemoryBoard.h"
#include "MemoryUI.h"
#include "FourByFour.h"
#include "Pyramid.h"

#include <iostream>
#include <limits>
#include <memory>

using namespace std;

void play_Numeric_TicTacToe() {
    auto ui = make_shared<NumConsoleUI>();
    auto board = make_shared<NumBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_Memory_TicTacToe() {
    auto board = make_shared<MemoryBoard>();
    auto ui = make_shared<MemoryUI>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_FourByFour_TicTacToe() {
    auto board = make_shared<FourByFourBoard>();
    auto ui = make_shared<FourByFourUI>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Pyramid_TicTacToe() {
    auto board = make_shared<PyramidBoard>();
    auto ui = make_shared<PyramidUI>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        cout << "\n==================================================================\n"
            << "   Welcome to our games project, please choose the game you want.\n"
            << "==================================================================\n"
            << "1. Numerical Tic-Tac-Toe\n"
            << "2. Memory Tic-Tac-Toe\n"
            << "3. 4 x 4 Tic-Tac-Toe\n"
            << "4. Pyramid Tic-Tac-Toe\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 1:
            play_Numeric_TicTacToe();
            break;

        case 2:
            play_Memory_TicTacToe();
            break;

        case 3:
            play_FourByFour_TicTacToe();
            break;

        case 4:
            play_Pyramid_TicTacToe();
            break;

        default:
            cout << "Invalid choice. Try again.\n";
            break;
        }
    }

    return 0;
}

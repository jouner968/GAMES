#include "BoardGame_Framework.h"
#include "Numerical.h"
#include <iostream>

using namespace std;

void play_Numeric_TicTacToe() {
    //auto ui = make_shared<XOConsoleUI>();
    auto board = make_shared<NumBoard>();
    //auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        cout << "\n===============================================================================\n"
            << "   Welcom to our games project, please choose the number of game you want to play.\n"
            << "==================================================================================\n"
            << "1. Numerical Tic-Tac-Toe\n"
            << "2. Memory Tic-Tac-Toe\n"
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
        default:
            cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}
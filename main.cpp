#include <optional>
#include "BoardGame_Framework.h"
#include "Numerical.h"
#include "Numerical_UI.h"
#include "MemoryBoard.h"
#include "MemoryUI.h"
#include "FourByFour.h"
#include "Pyramid.h"
#include "SUS_TicTacToe.h"
#include "FourInRow.h"
#include "Diamond_Game.h"
#include "FiveByFive_Game.h"
#include "Misere_Game.h"
#include "WordTTT_Game.h"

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

void play_SUS(){
    auto board = make_shared<SUSBoard>();
    auto ui = make_shared<SUSConsoleUI>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_FourInRow(){
    auto board = make_shared<FourInRowBoard>();
    auto ui = make_shared<FourInRowConsoleUI>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play5x5(){
    auto board = make_shared<FiveByFiveBoard>();
    auto ui = make_shared<FiveByFiveConsoleUI>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

/*void play_WordTTT(){
    auto board = make_shared<WordBoard>();
    auto ui = make_shared<WordConsoleUI>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}*/

int main() {
    while (true) {
        cout << "\n==================================================================\n"
            << "   Welcome to our games project, please choose the game you want.\n"
            << "==================================================================\n"
            << "1. Numerical Tic-Tac-Toe\n"
            << "2. Memory Tic-Tac-Toe\n"
            << "3. 4 x 4 Tic-Tac-Toe\n"
            << "4. Pyramid Tic-Tac-Toe\n"
            << "5. SUS Tic-Tac-Toe\n"
            << "6. Four In a Row\n"
            << "7. diamond game\n"
            << "8. 5x5 Tic-Tac-Toe\n"
            << "9. Misere game\n"
            << "10. WordTTT Game\n"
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

        case 5:
            play_SUS();
            break;
            
        case 6:
            play_FourInRow();
            break;

        case 7:
            play_diamond();
            break;

        case 8:
            play5x5();
            break;

        case 9:
            play_misere();
            break;

        case 10:
            play_word_tictactoe();
            break;

        default:
            cout << "Invalid choice. Try again.\n";
            break;
        }
    }

    return 0;
}

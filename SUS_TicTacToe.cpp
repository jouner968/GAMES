#include "SUS_TicTacToe.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <string>

using namespace std;

// ==================== SUSBoard ====================

SUSBoard::SUSBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();
    
    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;

    string word = "";
    if (sym == 'U'){

        if( (x == 2 && y == 1) || (x == 0 && y == 1) ){
            word = string(1 ,board[x][0]) + board[x][1] + board[x][2];
            if(word == "SUS") player2+=1;

        }else if( (x == 1 && y == 2) || (x == 1 && y == 0)){
            word = string(1, board[0][y]) + board[1][y] + board[2][y];
            if(word == "SUS") player2+=1;

        }else if(x == 1 && y == 1){
            word = string(1, board[x][0]) + board[x][1] + board[x][2];
            if(word == "SUS") player2+=1;

            word = string(1, board[0][y]) + board[1][y] + board[2][y];
            if(word == "SUS") player2+=1;

            word = string(1, board[0][0]) + board[1][1] + board[2][2];
            if(word == "SUS") player2+=1;

            word = string(1, board[0][2]) + board[1][1] + board[2][0];
            if(word == "SUS") player2+=1;
        }

    }else if(sym == 'S'){

        if( (x == 2 && y == 1) || (x == 0 && y == 1)){
            word = string(1 ,board[0][y]) + board[1][y] + board[2][y];
            if(word == "SUS") player1+=1;

        }else if( (x == 1 && y == 2) || (x == 1 && y == 0)){
            word = string(1, board[x][0]) + board[x][1] + board[x][2];
            if(word == "SUS") player1+=1;

        }else if((x == 2 && y == 0) || (x == 0 && y == 2)){
            word = string(1, board[0][y]) + board[1][y] + board[2][y];
            if(word == "SUS") player1+=1;

            word = string(1, board[x][0]) + board[x][1] + board[x][2];
            if(word == "SUS") player1+=1;

            word = string(1, board[0][2]) + board[1][1] + board[2][0];
            if(word == "SUS") player1+=1;

        }else if( (x == 0 && y == 0) || (x == 2 && y == 2)){
            word = string(1, board[0][y]) + board[1][y] + board[2][y];
            if(word == "SUS") player1+=1;

            word = string(1, board[x][0]) + board[x][1] + board[x][2];
            if(word == "SUS") player1+=1;

            word = string(1, board[0][0]) + board[1][1] + board[2][2];
            if(word == "SUS") player1+=1;

        }


    }

    return true;
}

bool SUSBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool SUSBoard::is_lose(const bgf::Player<char>& player) const{
    if(n_moves == 9 && (player1 < player2) ){
        return true;
    }else{
        return false;
    }
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol(); 
    if (n_moves != 9){
        return false;

    }else{
        if(player1 > player2){
            return true;

        }else if(player2 > player1){
            return false;
        }
    }

    return false;
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && (player1 == player2);
}

std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
    return make_unique<SUSBoard>(*this);
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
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

// ==================== SUSMinimaxPlayer ====================

SUSMinimaxPlayer::SUSMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char SUSMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'S') ? 'U' : 'S';
}

int SUSMinimaxPlayer::evaluate(const SUSBoard& b) const {
    int s = b.get_score_s();
    int u = b.get_score_u();
    return (this->symbol == 'S') ? (s - u) : (u - s);
}

int SUSMinimaxPlayer::minimax(SUSBoard& sim_board, bool is_maximizing) const {
    if (sim_board.get_n_moves() == 9) {
        return evaluate(sim_board);
    }

    char sym = is_maximizing ? this->symbol : opponent_symbol();
    int best = is_maximizing ? std::numeric_limits<int>::min()
                             : std::numeric_limits<int>::max();

    for (const auto& move : sim_board.get_valid_moves(sym)) {
        int s = sim_board.get_score_s();
        int u = sim_board.get_score_u();

        sim_board.update_board(move);
        int score = minimax(sim_board, !is_maximizing);
        sim_board.undo_move(move);

        sim_board.set_scores(s, u);

        if (is_maximizing) best = std::max(best, score);
        else               best = std::min(best, score);
    }
    return best;
}

std::optional<bgf::Move<char>> SUSMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> cloned = board->clone();
    SUSBoard* sim_board = dynamic_cast<SUSBoard*>(cloned.get());
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        int s = sim_board->get_score_s();
        int u = sim_board->get_score_u();

        sim_board->update_board(move);
        int score = minimax(*sim_board, false);
        sim_board->undo_move(move);
        sim_board->set_scores(s, u);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}

// ==================== SUSConsoleUI ====================

SUSConsoleUI::SUSConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<SUSMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player S", 'S'),
        create_player("Player U", 'U')
    };
}

std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
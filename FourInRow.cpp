#include "FourInRow.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <cmath>
#include <memory>

using namespace std;

// ==================== FourInRowBoard ====================

FourInRowBoard::FourInRowBoard()
    : bgf::Board<char>(6, 7, BLANK) {
}

bool FourInRowBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK || (in_bounds(x+1,y) && board[x+1][y] == BLANK)) {
        return false;
    }

    board[x][y] = sym;
    currX = x;
    currY = y;
    ++n_moves;
    return true;
}

bool FourInRowBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool FourInRowBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    int count = 0;

    for(int j = currY-3 ; j <= currY+3 ; j++){
        if(in_bounds(currX,j) && board[currX][j] == s){
            count++;

        }else{
            count = 0;
        }

        if(count >= 4){
            count = 0;
            return true;
        }    
    }
    
    count = 0;
    for(int i = currX ; i <= currX+3 ; i++){
        if(in_bounds(i,currY) && board[i][currY] == s){
            count++;
        }else{
            count = 0;
        }

        if(count >= 4){
            count = 0;
            return true;
        }    
    }

    count = 0;
    for(int i = currX-3, j = currY-3 ; i <= currX+3 && j <= currY+3 ; i++ ,j++){
        if(in_bounds(i,j) && board[i][j] == s){
            count++;
        }else{
            count = 0;
        }

        if(count >= 4){
            count = 0;
            return true;
        }
    }

    count = 0;
    for(int i = currX+3, j = currY-3 ; i >= currX-3 && j <= currY+3 ; i-- ,j++){
        if(in_bounds(i,j) && board[i][j] == s){
            count++;
        }else{
            count = 0;
        }

        if(count >= 4){
            count = 0;
            return true;
        }
    }

    return false;
    
}

bool FourInRowBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 42 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> FourInRowBoard::clone() const {
    return std::make_unique<FourInRowBoard>(*this);
}

vector<bgf::Move<char>> FourInRowBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    moves.reserve(42 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if ((board[i][j] == BLANK && i == rows-1) || (board[i][j] == BLANK && in_bounds(i+1,j) && board[i+1][j] != BLANK) ) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== FourInRowMinimaxPlayer ====================

FourInRowMinimaxPlayer::FourInRowMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char FourInRowMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int FourInRowMinimaxPlayer::score_window(int mine, int theirs) const {
    if (mine > 0 && theirs > 0) return 0;      
    if (mine == 3) return 50;
    if (mine == 2) return 10;
    if (mine == 1) return 1;
    if (theirs == 3) return -80;               
    if (theirs == 2) return -10;
    if (theirs == 1) return -1;
    return 0;
}

int FourInRowMinimaxPlayer::evaluate(const bgf::Board<char>& b) const {
    char me = this->symbol;
    char opp = opponent_symbol();
    int R = b.get_rows();
    int C = b.get_columns();
    int score = 0;

    for (int i = 0; i < R; ++i)
        if (b.get_cell(i, C / 2) == me) score += 3;
        else if (b.get_cell(i, C / 2) == opp) score -= 3;

    const int dx[4] = { 0, 1, 1, 1 };
    const int dy[4] = { 1, 0, 1, -1 };

    for (int i = 0; i < R; ++i) {
        for (int j = 0; j < C; ++j) {
            for (int d = 0; d < 4; ++d) {
                int ei = i + 3 * dx[d];
                int ej = j + 3 * dy[d];
                if (!b.in_bounds(ei, ej)) continue;

                int mine = 0, theirs = 0;
                for (int k = 0; k < 4; ++k) {
                    char c = b.get_cell(i + k * dx[d], j + k * dy[d]);
                    if (c == me) ++mine;
                    else if (c == opp) ++theirs;
                }
                score += score_window(mine, theirs);
            }
        }
    }
    return score;
}

int FourInRowMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, int alpha, int beta,
                                    bool is_maximizing, const bgf::Move<char>& last_move) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (is_maximizing) {
        if (sim_board.is_win(opp_probe)) return -100000 - depth;
    }
    else {
        if (sim_board.is_win(self_probe)) return 100000 + depth;
    }

    if (sim_board.get_n_moves() == 42) return 0;   
    if (depth == 0) return evaluate(sim_board);

    char sym = is_maximizing ? this->symbol : opponent_symbol();
    std::vector<bgf::Move<char>> moves = sim_board.get_valid_moves(sym);

    std::sort(moves.begin(), moves.end(),
        [](const bgf::Move<char>& a, const bgf::Move<char>& b) {
            return std::abs(a.get_y() - 3) < std::abs(b.get_y() - 3);
        });

    if (is_maximizing) {
        int best = std::numeric_limits<int>::min();
        for (const auto& move : moves) {
            sim_board.update_board(move);
            int score = minimax(sim_board, depth - 1, alpha, beta, false, move);
            sim_board.undo_move(move);

            best = std::max(best, score);
            alpha = std::max(alpha, best);
            if (alpha >= beta) break;
        }
        return best;
    }
    else {
        int best = std::numeric_limits<int>::max();
        for (const auto& move : moves) {
            sim_board.update_board(move);
            int score = minimax(sim_board, depth - 1, alpha, beta, true, move);
            sim_board.undo_move(move);

            best = std::min(best, score);
            beta = std::min(beta, best);
            if (alpha >= beta) break;
        }
        return best;
    }
}

std::optional<bgf::Move<char>> FourInRowMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    std::sort(candidates.begin(), candidates.end(),
        [](const bgf::Move<char>& a, const bgf::Move<char>& b) {
            return std::abs(a.get_y() - 3) < std::abs(b.get_y() - 3);
        });

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = candidates[0];

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, MAX_DEPTH - 1,
                            std::numeric_limits<int>::min(),
                            std::numeric_limits<int>::max(),
                            false, move);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}

// ==================== FourInRowConsoleUI ====================

FourInRowConsoleUI::FourInRowConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

array<shared_ptr<bgf::Player<char>>, 2> FourInRowConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<FourInRowMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

optional<bgf::Move<char>> FourInRowConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 5 for x and 0 to 6 for y): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 5 || y < 0 || y > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 to 5 for x and 0 to 6 for y: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
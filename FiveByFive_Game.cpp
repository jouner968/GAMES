#include "FiveByFive_Game.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>

// Four directions (right, down, down-right, down-left) cover every possible 3 in a row .
static const int DR[4] = { 0, 1, 1, 1 };
static const int DC[4] = { 1, 0, 1, -1 };

FiveByFiveBoard::FiveByFiveBoard()
    : bgf::Board<char>(SIZE, SIZE, BLANK) {
}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (is_finished() || sym == BLANK) return false;
    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;

    board[x][y] = sym;
    n_moves++;
    return true;
}

// It is used by the AI to revert test moves during search.
bool FiveByFiveBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) return false;

    board[x][y] = BLANK;
    n_moves--;
    return true;
}

int FiveByFiveBoard::count_sequences(char symbol) const {
    int total = 0;

    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            for (int d = 0; d < 4; d++) {
                int r2 = r + 2 * DR[d];
                int c2 = c + 2 * DC[d];
                if (r2 < 0 || r2 >= SIZE || c2 < 0 || c2 >= SIZE) continue;

                if (board[r][c] == symbol &&
                    board[r + DR[d]][c + DC[d]] == symbol &&
                    board[r2][c2] == symbol) {
                    total++;
                }
            }
        }
    }
    return total;
}

// Counts 3 cell lines that have 2 of our marks and 1 empty spot (we use it for AI scoring).
int FiveByFiveBoard::count_open_pairs(char symbol) const {
    int total = 0;

    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            for (int d = 0; d < 4; d++) {
                int r2 = r + 2 * DR[d];
                int c2 = c + 2 * DC[d];
                if (r2 < 0 || r2 >= SIZE || c2 < 0 || c2 >= SIZE) continue;

                char a = board[r][c];
                char b = board[r + DR[d]][c + DC[d]];
                char e = board[r2][c2];

                int mine = (a == symbol) + (b == symbol) + (e == symbol);
                int blanks = (a == BLANK) + (b == BLANK) + (e == BLANK);
                if (mine == 2 && blanks == 1) total++;
            }
        }
    }
    return total;
}

bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    if (!is_finished()) return false;
    char me = player.get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';
    return count_sequences(me) > count_sequences(opp);
}

bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {
    if (!is_finished()) return false;
    char me = player.get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';
    return count_sequences(me) < count_sequences(opp);
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {
    if (!is_finished()) return false;
    char me = player.get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';
    return count_sequences(me) == count_sequences(opp);
}

std::unique_ptr<bgf::Board<char>> FiveByFiveBoard::clone() const {
    return std::make_unique<FiveByFiveBoard>(*this);
}

std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (is_finished()) return moves;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// --- AI Player ---

FiveByFiveSmartPlayer::FiveByFiveSmartPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char FiveByFiveSmartPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

int FiveByFiveSmartPlayer::evaluate(const FiveByFiveBoard& sim) const {
    char opp = opponent_symbol();
    int seq_diff = sim.count_sequences(symbol) - sim.count_sequences(opp);

    // If the game is over then only the final score difference matters.
    if (sim.is_finished()) return 1000 * seq_diff;

    int pair_diff = sim.count_open_pairs(symbol) - sim.count_open_pairs(opp);
    return 10 * seq_diff + pair_diff;
}

int FiveByFiveSmartPlayer::minimax(FiveByFiveBoard& sim, int depth, int alpha, int beta, bool maximizing) const {
    if (depth == 0 || sim.is_finished()) return evaluate(sim);

    char mover = maximizing ? symbol : opponent_symbol();
    auto moves = sim.get_valid_moves(mover);
    if (moves.empty()) return evaluate(sim);

    if (maximizing) {
        int best = -1000000;
        for (const auto& m : moves) {
            sim.update_board(m);
            best = std::max(best, minimax(sim, depth - 1, alpha, beta, false));
            sim.undo_move(m);

            alpha = std::max(alpha, best);
            if (beta <= alpha) break; // prune
        }
        return best;
    } else {
        int best = 1000000;
        for (const auto& m : moves) {
            sim.update_board(m);
            best = std::min(best, minimax(sim, depth - 1, alpha, beta, true));
            sim.undo_move(m);

            beta = std::min(beta, best);
            if (beta <= alpha) break; // prune
        }
        return best;
    }
}

std::optional<bgf::Move<char>> FiveByFiveSmartPlayer::choose_move() {
    const bgf::Board<char>* real_board = get_board_ptr();
    if (!real_board) return std::nullopt;

    // Get a copy from the board so we don't mess up the real game state while searching.
    auto copy = real_board->clone();
    auto* sim = dynamic_cast<FiveByFiveBoard*>(copy.get());
    if (!sim) return std::nullopt;

    auto candidates = sim->get_valid_moves(symbol);
    if (candidates.empty()) return std::nullopt;

    int remaining = FiveByFiveBoard::MAX_MOVES - sim->get_n_moves();
    int depth = (remaining <= FULL_SEARCH_LIMIT) ? remaining : MID_DEPTH;

    int best_score = -1000000;
    std::vector<bgf::Move<char>> best_moves;

    for (const auto& m : candidates) {
        sim->update_board(m);
        int score = minimax(*sim, depth - 1, -1000000, 1000000, false);
        sim->undo_move(m);

        if (score > best_score) {
            best_score = score;
            best_moves.clear();
            best_moves.push_back(m);
        } else if (score == best_score) {
            best_moves.push_back(m);
        }
    }

    // Pick randomly among tied best moves so the AI isn't predictable.
    return best_moves[std::rand() % best_moves.size()];
}

// --- Console UI ---

FiveByFiveConsoleUI::FiveByFiveConsoleUI(std::shared_ptr<const FiveByFiveBoard> board)
    : bgf::ConsoleUI<char>(3), board_view(std::move(board)) {
}

std::shared_ptr<bgf::Player<char>> FiveByFiveConsoleUI::make_player(const std::string& label, char symbol) {
    std::string name = prompt_player_name(label);
    bgf::PlayerType type = prompt_player_type(label);

    if (type == bgf::PlayerType::RANDOM) {
        return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
    }
    if (type == bgf::PlayerType::AI) {
        return std::make_shared<FiveByFiveSmartPlayer>(name, symbol);
    }
    return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FiveByFiveConsoleUI::setup_players() {
    return {
        make_player("Player X", 'X'),
        make_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        if (std::cin.eof()) return std::nullopt;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter two numbers from 0 to 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}

void FiveByFiveConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    bgf::ConsoleUI<char>::display_board_matrix(matrix);
    if (board_view) {
        std::cout << "Score -> X: " << board_view->count_sequences('X')
                  << "   O: " << board_view->count_sequences('O')
                  << "   (moves: " << board_view->get_n_moves()
                  << "/" << FiveByFiveBoard::MAX_MOVES << ")\n";
    }
}

void play_five_by_five() {
    auto board = std::make_shared<FiveByFiveBoard>();
    auto ui = std::make_shared<FiveByFiveConsoleUI>(board);
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
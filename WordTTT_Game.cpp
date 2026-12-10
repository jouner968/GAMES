#include "WordTTT_Game.h"
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <limits>

// All  the 8 winning lines on a 3x3 board: 3 rows, 3 columns, 2 diagonals.
static const int LINES[8][3][2] = {
    {{0,0},{0,1},{0,2}}, {{1,0},{1,1},{1,2}}, {{2,0},{2,1},{2,2}},
    {{0,0},{1,0},{2,0}}, {{0,1},{1,1},{2,1}}, {{0,2},{1,2},{2,2}},
    {{0,0},{1,1},{2,2}}, {{0,2},{1,1},{2,0}}
};

static char to_upper(char c) {
    return static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
}

static bool is_letter(char c) {
    return std::isalpha(static_cast<unsigned char>(c)) != 0;
}

// --- WordDictionary ---

bool WordDictionary::load(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return false;

    words.clear();
    std::string word;
    while (file >> word) {
        if (word.size() != 3) continue;

        bool valid = true;
        for (char& c : word) {
            if (!is_letter(c)) {
                valid = false;
                break;
            }
            c = to_upper(c);
        }
        if (valid) words.insert(word);
    }
    return !words.empty();
}

bool WordDictionary::load_first_available(const std::vector<std::string>& paths) {
    for (const auto& path : paths) {
        if (load(path)) return true;
    }
    return false;
}

bool WordDictionary::contains(const std::string& word) const {
    return words.count(word) > 0;
}

// --- WordBoard ---

WordBoard::WordBoard(std::shared_ptr<const WordDictionary> dict)
    : bgf::Board<char>(3, 3, BLANK), dictionary(std::move(dict)) {
}

bool WordBoard::forms_word(char a, char b, char c) const {
    std::string forward{ a, b, c };
    if (dictionary->contains(forward)) return true;

    if (ALLOW_REVERSE) {
        std::string backward{ c, b, a };
        if (dictionary->contains(backward)) return true;
    }
    return false;
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK || !is_letter(letter)) return false;

    board[x][y] = to_upper(letter);
    n_moves++;
    return true;
}

// Used by the AI to undo test moves during search.
bool WordBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) return false;

    board[x][y] = BLANK;
    n_moves--;
    return true;
}

bool WordBoard::has_word() const {
    for (int i = 0; i < 8; i++) {
        char a = board[LINES[i][0][0]][LINES[i][0][1]];
        char b = board[LINES[i][1][0]][LINES[i][1][1]];
        char c = board[LINES[i][2][0]][LINES[i][2][1]];
        if (a == BLANK || b == BLANK || c == BLANK) continue;
        if (forms_word(a, b, c)) return true;
    }
    return false;
}

// It checks if there is a line with 2 letters and 1 empty cell that can form a word right now.
bool WordBoard::has_winning_move() const {
    for (int i = 0; i < 8; i++) {
        char cells[3];
        int blank_idx = -1;
        int blanks = 0;

        for (int k = 0; k < 3; k++) {
            cells[k] = board[LINES[i][k][0]][LINES[i][k][1]];
            if (cells[k] == BLANK) {
                blank_idx = k;
                blanks++;
            }
        }
        if (blanks != 1) continue;

        for (char letter = 'A'; letter <= 'Z'; letter++) {
            cells[blank_idx] = letter;
            if (forms_word(cells[0], cells[1], cells[2])) return true;
        }
    }
    return false;
}

// The game stops as soon as a word is formed, so who just moved wins.
bool WordBoard::is_win(const bgf::Player<char>&) const {
    return has_word();
}

bool WordBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves == 9 && !has_word();
}

std::unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    return std::make_unique<WordBoard>(*this);
}

std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// --- Random Player ---

WordRandomPlayer::WordRandomPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::RANDOM) {
}

std::optional<bgf::Move<char>> WordRandomPlayer::choose_move() {
    const bgf::Board<char>* board = get_board_ptr();
    if (!board) return std::nullopt;

    auto cells = board->get_valid_moves('A');
    if (cells.empty()) return std::nullopt;

    const auto& cell = cells[std::rand() % cells.size()];
    char letter = static_cast<char>('A' + (std::rand() % 26));
    return bgf::Move<char>(cell.get_x(), cell.get_y(), letter);
}

// --- Smart AI Player ---

WordSmartPlayer::WordSmartPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

std::vector<bgf::Move<char>> WordSmartPlayer::all_letter_moves(const WordBoard& board) {
    std::vector<bgf::Move<char>> moves;
    for (char letter = 'A'; letter <= 'Z'; letter++) {
        auto with_letter = board.get_valid_moves(letter);
        moves.insert(moves.end(), with_letter.begin(), with_letter.end());
    }
    return moves;
}

// It counts how many safe replies the opponent has (moves that don't hand us a win).
int WordSmartPlayer::count_safe_replies(WordBoard& board) {
    int safe = 0;
    for (const auto& reply : all_letter_moves(board)) {
        board.update_board(reply);
        if (!board.has_word() && !board.has_winning_move()) {
            safe++;
        }
        board.undo_move(reply);
    }
    return safe;
}

std::optional<bgf::Move<char>> WordSmartPlayer::choose_move() {
    const bgf::Board<char>* real_board = get_board_ptr();
    if (!real_board) return std::nullopt;

    // Copy the board so we don't touch the real game while testing moves.
    auto copy = real_board->clone();
    auto* sim = dynamic_cast<WordBoard*>(copy.get());
    if (!sim) return std::nullopt;

    auto candidates = all_letter_moves(*sim);
    if (candidates.empty()) return std::nullopt;

    std::vector<bgf::Move<char>> winning;
    std::vector<bgf::Move<char>> safe;

    for (const auto& m : candidates) {
        sim->update_board(m);
        if (sim->has_word()) {
            winning.push_back(m);
        } else if (!sim->has_winning_move()) {
            safe.push_back(m);
        }
        sim->undo_move(m);
    }

    if (!winning.empty()) return winning[std::rand() % winning.size()];
    if (safe.empty()) return candidates[std::rand() % candidates.size()];

    // It picks the safe move that gives the opponent the fewest safe replies.
    int fewest = 1000000;
    std::vector<bgf::Move<char>> best;

    for (const auto& m : safe) {
        sim->update_board(m);
        int replies = count_safe_replies(*sim);
        sim->undo_move(m);

        if (replies < fewest) {
            fewest = replies;
            best.clear();
            best.push_back(m);
        } else if (replies == fewest) {
            best.push_back(m);
        }
    }

    return best[std::rand() % best.size()];
}

// --- Console UI ---

WordConsoleUI::WordConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::shared_ptr<bgf::Player<char>> WordConsoleUI::make_player(const std::string& label, char symbol) {
    std::string name = prompt_player_name(label);
    bgf::PlayerType type = prompt_player_type(label);

    if (type == bgf::PlayerType::RANDOM) {
        return std::make_shared<WordRandomPlayer>(name, symbol);
    }
    if (type == bgf::PlayerType::AI) {
        return std::make_shared<WordSmartPlayer>(name, symbol);
    }
    return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
}

// 1 and 2 are just player labels since players pick a new letter every turn.
std::array<std::shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
    return {
        make_player("Player 1", '1'),
        make_player("Player 2", '2')
    };
}

std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;
    std::cout << "\n" << player.get_name()
              << ", enter row (0-2), column (0-2) and a letter, e.g. 1 1 A: ";

    while (!(std::cin >> x >> y >> letter) || x < 0 || x > 2 || y < 0 || y > 2 || !is_letter(letter)) {
        if (std::cin.eof()) return std::nullopt;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter two numbers from 0 to 2, then a letter: ";
    }

    return bgf::Move<char>(x, y, to_upper(letter));
}

void play_word_tictactoe() {
    auto dictionary = std::make_shared<WordDictionary>();
    if (!dictionary->load_first_available({ "dic.txt", "../dic.txt", "../../dic.txt", "../../../dic.txt" })) {
        std::cout << "Could not find dic.txt. Put it next to the program or in the project folder.\n";
        return;
    }

    auto board = std::make_shared<WordBoard>(dictionary);
    auto ui = std::make_shared<WordConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
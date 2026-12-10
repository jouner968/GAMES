#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <unordered_set>
#include <vector>

// Word Tic-Tac-Toe (3x3 Board ):
// Each turn a player places any letter in an empty cell.
// First player to form a valid 3 letter word (row, column,  diagonal) wins.
class WordDictionary {
private:
    std::unordered_set<std::string> words; // It is stored in uppercase

public:
    bool load(const std::string& filename);
    bool load_first_available(const std::vector<std::string>& paths);

    bool contains(const std::string& word) const;
    std::size_t size() const { return words.size(); }
};

class WordBoard : public bgf::Board<char> {
public:
    static constexpr char BLANK = ' ';
    static constexpr bool ALLOW_REVERSE = true; // also count words spelled backwards

private:
    std::shared_ptr<const WordDictionary> dictionary;

    bool forms_word(char a, char b, char c) const;

public:
    explicit WordBoard(std::shared_ptr<const WordDictionary> dict);

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    bool has_word() const;
    bool has_winning_move() const;
};

// The Random computer player: picks a random empty cell and a random letter.
class WordRandomPlayer : public bgf::Player<char> {
public:
    WordRandomPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

// Smart AI (2 move lookahead):
// 1. Win right away if possible.
// 2. else avoid moves that let the opponent win next turn.
// 3. Among safe moves it picks the one that we lead to leaving the opponent the fewest safe replies.
class WordSmartPlayer : public bgf::Player<char> {
private:
    static std::vector<bgf::Move<char>> all_letter_moves(const WordBoard& board);
    static int count_safe_replies(WordBoard& board);

public:
    WordSmartPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

// Handles console Input / Output  (players enter: row col letter).
class WordConsoleUI : public bgf::ConsoleUI<char> {
private:
    std::shared_ptr<bgf::Player<char>> make_player(const std::string& label, char symbol);

public:
    WordConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

void play_word_tictactoe();
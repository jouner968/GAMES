
#pragma once

#include "BoardGame_Framework.h"
#include "FourByFourBoard.h"

#include <random>
#include <string>

class FourByFourRandomPlayer : public bgf::Player<char> {
private:
    std::mt19937 rng{ std::random_device{}() };

public:
    FourByFourRandomPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};


class FourByFourUI : public bgf::ConsoleUI<char> {
public:
    FourByFourUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
        setup_players() override;

    std::optional<bgf::Move<char>>
        get_human_move(const bgf::Player<char>& player) override;
};

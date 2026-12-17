#ifndef NUMERICAL_XO_GAME_H
#define NUMERICAL_XO_GAME_H

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>
#include <string>

class NumericalXOBoard : public bgf::Board<int>
{
public:

    NumericalXOBoard();

    bool update_board(const bgf::Move<int>& move) override;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;
};

class NumericalXOConsoleUI : public bgf::ConsoleUI<int>
{
private:
    bool read_integer(int& value);

public:
    NumericalXOConsoleUI();

    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;
    std::optional<bgf::Move<int>> get_human_move(
        const bgf::Player<int>& player) override;
    void display_board_matrix(
        const std::vector<std::vector<int>>& matrix) const override;
};

std::shared_ptr<bgf::UI<int>> createNumericalXOConsoleUI();

#endif

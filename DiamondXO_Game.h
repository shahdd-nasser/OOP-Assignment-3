
#ifndef DIAMOND_XO_GAME_H
#define DIAMOND_XO_GAME_H

#include "BoardGame_Framework.h"

// ================= DIAMOND BOARD =================

class DiamondXOBoard : public bgf::Board<char>
{
public:
    DiamondXOBoard();

    bool is_valid_cell(int row, int col) const;

    bool update_board(const bgf::Move<char>& move) override;

    bool check_line(int row, int col, int dr, int dc,
                    char symbol, int length) const;

    bool is_win(const bgf::Player<char>& player) const override;

    bool is_draw(const bgf::Player<char>& player) const override;
};

// ================= CONSOLE UI =================

class DiamondXOConsoleUI : public bgf::ConsoleUI<char>
{
public:
    DiamondXOConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
    setup_players() override;

    std::optional<bgf::Move<char>>
    get_human_move(const bgf::Player<char>& player) override;

    void display_board_matrix(
        const std::vector<std::vector<char>>& matrix
    ) const override;
};

#endif
 
#ifndef MISERE_XO_GAME_H
#define MISERE_XO_GAME_H

#include "BoardGame_Framework.h"

// ==========================================
// Misere Tic-Tac-Toe Board
// ==========================================

class MisereXOBoard : public bgf::Board<char>
{
public:

    MisereXOBoard();

    bool update_board(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;

    bool is_lose(const bgf::Player<char>& player) const override;

    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};


// ==========================================
// Misere Tic-Tac-Toe Console UI
// ==========================================

class MisereXOConsoleUI : public bgf::ConsoleUI<char>
{
public:

    MisereXOConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
    setup_players() override;

    std::optional<bgf::Move<char>>
    get_human_move(const bgf::Player<char>& player) override;
};

#endif      
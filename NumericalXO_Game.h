
#ifndef NUMERICAL_XO_GAME_H
#define NUMERICAL_XO_GAME_H

#include "BoardGame_Framework.h"

class NumericalXOBoard : public bgf::Board<int>
{
public:
    NumericalXOBoard();

    bool update_board(const bgf::Move<int>& move) override;

    bool is_win(const bgf::Player<int>& player) const override;

    bool is_draw(const bgf::Player<int>& player) const override;
};

#endif
  
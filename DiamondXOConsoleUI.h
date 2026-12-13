
#ifndef DIAMOND_XO_CONSOLE_UI_H
#define DIAMOND_XO_CONSOLE_UI_H

#include "BoardGame_Framework.h"

class DiamondXOConsoleUI : public bgf::ConsoleUI<char>
{
public:
    DiamondXOConsoleUI()
        : bgf::ConsoleUI<char>(3)
    {
    }

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
    setup_players() override;

    std::optional<bgf::Move<char>>
    get_human_move(const bgf::Player<char>& player) override;
};

#endif
  
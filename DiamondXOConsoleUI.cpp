
#include "DiamondXOConsoleUI.h"

// Set up the two players
std::array<std::shared_ptr<bgf::Player<char>>, 2>
DiamondXOConsoleUI::setup_players()
{
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    std::string name1 = prompt_player_name("Player 1");

    players[0] = std::make_shared<bgf::Player<char>>(
        name1, 'X', bgf::PlayerType::HUMAN
    );

    std::string name2 = prompt_player_name("Player 2");

    players[1] = std::make_shared<bgf::Player<char>>(
        name2, 'O', bgf::PlayerType::HUMAN
    );

    return players;
}

// Get a move from the current player
std::optional<bgf::Move<char>>
DiamondXOConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    int row, col;

    std::cout << player.get_name()
              << " (" << player.get_symbol()
              << "), enter row and column: ";

    std::cin >> row >> col;

    return bgf::Move<char>(row, col, player.get_symbol());
}
 
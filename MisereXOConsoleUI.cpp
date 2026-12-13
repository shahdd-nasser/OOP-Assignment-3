
#include "MisereXOConsoleUI.h"

std::array<std::shared_ptr<bgf::Player<char>>, 2>
MisereXOConsoleUI::setup_players()
{
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    // Create Player 1
    std::string name1 = prompt_player_name("Player 1");
    players[0] = std::make_shared<bgf::Player<char>>(
        name1, 'X', bgf::PlayerType::HUMAN
    );

    // Create Player 2
    std::string name2 = prompt_player_name("Player 2");
    players[1] = std::make_shared<bgf::Player<char>>(
        name2, 'O', bgf::PlayerType::HUMAN
    );

    return players;
}

std::optional<bgf::Move<char>>
MisereXOConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    int row, col;

    std::cout << player.get_name()
              << " (" << player.get_symbol()
              << "), enter your move (row and column): ";

    std::cin >> row >> col;

    return bgf::Move<char>(row, col, player.get_symbol());
}
 
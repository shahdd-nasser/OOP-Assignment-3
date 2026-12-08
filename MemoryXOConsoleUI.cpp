#include "MemoryXOConsoleUI.h"

MemoryXOConsoleUI::MemoryXOConsoleUI()
    : bgf::ConsoleUI<char>()
{
} 
std::array<std::shared_ptr<bgf::Player<char>>, 2>
MemoryXOConsoleUI::setup_players()
{
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    std::string name1 = this->prompt_player_name("Player 1");
    std::string name2 = this->prompt_player_name("Player 2");

    players[0] = std::make_shared<bgf::Player<char>>(
        name1, 'X', bgf::PlayerType::HUMAN
    );

    players[1] = std::make_shared<bgf::Player<char>>(
        name2, 'O', bgf::PlayerType::HUMAN
    );

    return players;
} 

std::optional<bgf::Move<char>>
MemoryXOConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    int row, col;

    std::cout << player.get_name() << " ("
              << player.get_symbol()
              << "), enter row and column: ";

    while (!(std::cin >> row >> col))
    {
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );

        std::cout << "Invalid input. Enter two numbers: ";
    }

    return bgf::Move<char>(row, col, player.get_symbol());
} 
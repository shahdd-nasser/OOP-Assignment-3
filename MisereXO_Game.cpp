#include "MisereXO_Game.h"

// ==========================================
// Misere Tic-Tac-Toe Board Implementation
// ==========================================

// Constructor
MisereXOBoard::MisereXOBoard()
    : bgf::Board<char>(3, 3, ' ')
{
}


// Update the board
bool MisereXOBoard::update_board(const bgf::Move<char>& move)
{
    int row = move.get_x();
    int col = move.get_y();
    char symbol = move.get_symbol();

    // Check board boundaries
    if (!in_bounds(row, col))
        return false;

    // Check if the cell is empty
    if (board[row][col] != ' ')
        return false;

    // Check valid symbols
    if (symbol != 'X' && symbol != 'O')
        return false;

    // Place the symbol
    board[row][col] = symbol;
    n_moves++;

    return true;
}


// Check if a player wins
// In Misere Tic-Tac-Toe, nobody wins by completing a line.
// The player who completes a line loses instead.
bool MisereXOBoard::is_win(const bgf::Player<char>& player) const
{
    return false;
}


// Check if a player loses
bool MisereXOBoard::is_lose(const bgf::Player<char>& player) const
{
    char symbol = player.get_symbol();

    // Check rows and columns
    for (int i = 0; i < 3; i++)
    {
        // Check row
        if (board[i][0] == symbol &&
            board[i][1] == symbol &&
            board[i][2] == symbol)
        {
            return true;
        }

        // Check column
        if (board[0][i] == symbol &&
            board[1][i] == symbol &&
            board[2][i] == symbol)
        {
            return true;
        }
    }

    // Check diagonals
    if ((board[0][0] == symbol &&
         board[1][1] == symbol &&
         board[2][2] == symbol) ||

        (board[0][2] == symbol &&
         board[1][1] == symbol &&
         board[2][0] == symbol))
    {
        return true;
    }

    return false;
}


// Check if the game is a draw
bool MisereXOBoard::is_draw(const bgf::Player<char>& player) const
{
    return n_moves == 9;
}


// Return all available moves for the Random Computer
std::vector<bgf::Move<char>>
MisereXOBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 3; col++)
        {
            if (board[row][col] == ' ')
            {
                moves.push_back(
                    bgf::Move<char>(row, col, symbol)
                );
            }
        }
    }

    return moves;
}


// ==========================================
// Misere Tic-Tac-Toe Console UI Implementation
// ==========================================

// Constructor
MisereXOConsoleUI::MisereXOConsoleUI()
    : bgf::ConsoleUI<char>(3)
{
}


// Set up the two players
std::array<std::shared_ptr<bgf::Player<char>>, 2>
MisereXOConsoleUI::setup_players()
{
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    for (int i = 0; i < 2; i++)
    {
        std::string label = "Player " + std::to_string(i + 1);

        // Get player name
        std::string name = prompt_player_name(label);

        // Choose player type
        int choice;

        std::cout << "\nChoose " << label << " type:\n";
        std::cout << "1. Human\n";
        std::cout << "2. Random Computer\n";
        std::cout << "> ";

        while (!(std::cin >> choice) || choice < 1 || choice > 2)
        {
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );

            std::cout << "Invalid choice. Enter 1 or 2: ";
        }

        char symbol = (i == 0) ? 'X' : 'O';

        // Create the selected player
        if (choice == 1)
        {
            players[i] = std::make_shared<bgf::Player<char>>(
                name, symbol, bgf::PlayerType::HUMAN
            );
        }
        else
        {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(
                name, symbol
            );
        }
    }

    return players;
}


// Get a move from a human player
std::optional<bgf::Move<char>>
MisereXOConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    int row, col;

    std::cout << "\n" << player.get_name()
              << " (" << player.get_symbol() << ")"
              << ", enter row and column: ";

    if (!(std::cin >> row >> col))
    {
        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );

        return std::nullopt;
    }

    return bgf::Move<char>(row, col, player.get_symbol());
} 
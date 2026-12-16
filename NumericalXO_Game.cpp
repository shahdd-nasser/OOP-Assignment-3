#include "NumericalXO_Game.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
using namespace std;

// Constructor
NumericalXOBoard::NumericalXOBoard()
    : bgf::Board<int>(3, 3, 0)
{
}

// Update Board
bool NumericalXOBoard::update_board(const bgf::Move<int>& move)
{
    int row = move.get_x();
    int col = move.get_y();
    int number = move.get_symbol();

    if (row < 0 || row >= 3 || col < 0 || col >= 3)
        return false;

    if (board[row][col] != 0)
        return false;

    if (number < 1 || number > 9)
        return false;

    if (n_moves % 2 == 0 && number % 2 == 0)
        return false;

    if (n_moves % 2 == 1 && number % 2 != 0)
        return false;

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] == number)
                return false;
        }
    }

    board[row][col] = number;
    n_moves++;

    return true;
}

// Check Win
bool NumericalXOBoard::is_win(const bgf::Player<int>& player) const
{
    // Rows
    for (int i = 0; i < 3; i++)
    {
        if (board[i][0] != 0 &&
            board[i][1] != 0 &&
            board[i][2] != 0 &&
            board[i][0] + board[i][1] + board[i][2] == 15)
            return true;
    }

    // Columns
    for (int j = 0; j < 3; j++)
    {
        if (board[0][j] != 0 &&
            board[1][j] != 0 &&
            board[2][j] != 0 &&
            board[0][j] + board[1][j] + board[2][j] == 15)
            return true;
    }

    // First diagonal
    if (board[0][0] != 0 &&
        board[1][1] != 0 &&
        board[2][2] != 0 &&
        board[0][0] + board[1][1] + board[2][2] == 15)
        return true;

    // Second diagonal
    if (board[0][2] != 0 &&
        board[1][1] != 0 &&
        board[2][0] != 0 &&
        board[0][2] + board[1][1] + board[2][0] == 15)
        return true;

    return false;
}

// Check Draw
bool NumericalXOBoard::is_draw(const bgf::Player<int>& player) const
{
    return n_moves == 9 && !is_win(player);
}
 

NumericalXOConsoleUI::NumericalXOConsoleUI()
    : bgf::ConsoleUI<int>(3)
{
}

bool NumericalXOConsoleUI::read_integer(int& value)
{
    string line;
    string extra;

    if (!getline(cin, line))
        return false;

    stringstream input(line);

    if (!(input >> value) || (input >> extra))
    {
        cout << "Invalid input! Please enter one integer only.\n";
        return false;
    }

    return true;
}

array<shared_ptr<bgf::Player<int>>, 2>
NumericalXOConsoleUI::setup_players()
{
    cout << "\n===== Numerical Tic-Tac-Toe =====\n";

    string name1 = prompt_player_name("Player 1 (Odd Numbers)");
    string name2 = prompt_player_name("Player 2 (Even Numbers)");

    auto player1 = make_shared<bgf::Player<int>>(
        name1, 1, bgf::PlayerType::HUMAN);

    auto player2 = make_shared<bgf::Player<int>>(
        name2, 2, bgf::PlayerType::HUMAN);

    return {player1, player2};
}

optional<bgf::Move<int>> NumericalXOConsoleUI::get_human_move(
    const bgf::Player<int>& player)
{
    int number, row, col;

    cout << "\n" << player.get_name() << "'s turn.\n";

    if (player.get_symbol() == 1)
        cout << "Use odd numbers: 1, 3, 5, 7, 9\n";
    else
        cout << "Use even numbers: 2, 4, 6, 8\n";

    while (true)
    {
        cout << "Enter your number: ";

        if (!read_integer(number))
        {
            if (cin.eof())
                return nullopt;
            continue;
        }

        if (number < 1 || number > 9)
        {
            cout << "Error: Number must be between 1 and 9.\n";
            continue;
        }

        if (player.get_symbol() == 1 && number % 2 == 0)
        {
            cout << "Error: Player 1 must use an odd number.\n";
            continue;
        }

        if (player.get_symbol() == 2 && number % 2 != 0)
        {
            cout << "Error: Player 2 must use an even number.\n";
            continue;
        }

        bool used = false;
        const bgf::Board<int>* currentBoard = player.get_board_ptr();

        if (currentBoard != nullptr)
        {
            const auto& matrix = currentBoard->get_board_matrix();

            for (int i = 0; i < 3; i++)
            {
                for (int j = 0; j < 3; j++)
                {
                    if (matrix[i][j] == number)
                        used = true;
                }
            }
        }

        if (used)
        {
            cout << "Error: This number has already been used.\n";
            continue;
        }

        break;
    }

    while (true)
    {
        cout << "Enter row (0-2): ";

        if (!read_integer(row))
        {
            if (cin.eof())
                return nullopt;
            continue;
        }

        if (row < 0 || row > 2)
        {
            cout << "Error: Row must be between 0 and 2.\n";
            continue;
        }

        break;
    }

    while (true)
    {
        cout << "Enter column (0-2): ";

        if (!read_integer(col))
        {
            if (cin.eof())
                return nullopt;
            continue;
        }

        if (col < 0 || col > 2)
        {
            cout << "Error: Column must be between 0 and 2.\n";
            continue;
        }

        break;
    }

    const bgf::Board<int>* currentBoard = player.get_board_ptr();

    if (currentBoard != nullptr &&
        currentBoard->get_cell(row, col) != 0)
    {
        cout << "Error: This position is already occupied.\n";
        cout << "Please try again.\n";
        return nullopt;
    }

    return bgf::Move<int>(row, col, number);
}

void NumericalXOConsoleUI::display_board_matrix(
    const vector<vector<int>>& matrix) const
{
    cout << "\n       NUMERICAL TIC-TAC-TOE\n\n";
    cout << "       0     1     2\n";
    cout << "    -------------------\n";

    for (int i = 0; i < 3; i++)
    {
        cout << " " << i << "  |";

        for (int j = 0; j < 3; j++)
        {
            if (matrix[i][j] == 0)
                cout << setw(4) << "." << "  |";
            else
                cout << setw(4) << matrix[i][j] << "  |";
        }

        cout << "\n    -------------------\n";
    }

    cout << '\n';
}

shared_ptr<bgf::UI<int>> createNumericalXOConsoleUI()
{
    return make_shared<NumericalXOConsoleUI>();
}

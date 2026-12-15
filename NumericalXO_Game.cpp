
#include "NumericalXO_Game.h"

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
 
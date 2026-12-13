
#ifndef NUMERICAL_XO_GAME_H
#define NUMERICAL_XO_GAME_H

#include "BoardGame_Framework.h"

class NumericalXOBoard : public bgf::Board<int>
{
public:

    // Initialize a 3x3 board with 0 as the empty-cell value
    NumericalXOBoard() : bgf::Board<int>(3, 3, 0)
    {
    }

    bool update_board(const bgf::Move<int>& move) override
    {
        int row = move.get_x();
        int col = move.get_y();
        int number = move.get_symbol();

        // Check board boundaries
        if (row < 0 || row >= 3 || col < 0 || col >= 3)
            return false;

        // Check if the cell is empty
        if (board[row][col] != 0)
            return false;

        // Check if the number is between 1 and 9
        if (number < 1 || number > 9)
            return false;

        // Player 1 uses odd numbers
        if (n_moves % 2 == 0 && number % 2 == 0)
            return false;

        // Player 2 uses even numbers
        if (n_moves % 2 == 1 && number % 2 != 0)
            return false;

        // Prevent duplicate numbers
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                if (board[i][j] == number)
                    return false;
            }
        }

        // Place the number
        board[row][col] = number;
        n_moves++;

        return true;
    }

    bool is_win(const bgf::Player<int>& player) const override
    {
        // Check rows
        for (int i = 0; i < 3; i++)
        {
            if (board[i][0] != 0 &&
                board[i][1] != 0 &&
                board[i][2] != 0 &&
                board[i][0] + board[i][1] + board[i][2] == 15)
                return true;
        }

        // Check columns
        for (int j = 0; j < 3; j++)
        {
            if (board[0][j] != 0 &&
                board[1][j] != 0 &&
                board[2][j] != 0 &&
                board[0][j] + board[1][j] + board[2][j] == 15)
                return true;
        }

        // Check first diagonal
        if (board[0][0] != 0 &&
            board[1][1] != 0 &&
            board[2][2] != 0 &&
            board[0][0] + board[1][1] + board[2][2] == 15)
            return true;

        // Check second diagonal
        if (board[0][2] != 0 &&
            board[1][1] != 0 &&
            board[2][0] != 0 &&
            board[0][2] + board[1][1] + board[2][0] == 15)
            return true;

        return false;
    }

    bool is_draw(const bgf::Player<int>& player) const override
    {
        return n_moves == 9 && !is_win(player);
    }
};

#endif
 
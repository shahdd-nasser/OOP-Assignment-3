
#ifndef MISERE_XO_GAME_H
#define MISERE_XO_GAME_H

#include "BoardGame_Framework.h"

class MisereXOBoard : public bgf::Board<char>
{
public:

    MisereXOBoard() : bgf::Board<char>(3, 3, ' ')
    {
    }

    bool update_board(const bgf::Move<char>& move) override
    {
        int row = move.get_x();
        int col = move.get_y();
        char symbol = move.get_symbol();

        // Check board boundaries
        if (row < 0 || row >= 3 || col < 0 || col >= 3)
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

    bool is_lose(const bgf::Player<char>& player) const override
    {
        char symbol = player.get_symbol();

        // Check rows and columns
        for (int i = 0; i < 3; ++i)
        {
            if ((board[i][0] == symbol &&
                 board[i][1] == symbol &&
                 board[i][2] == symbol) ||

                (board[0][i] == symbol &&
                 board[1][i] == symbol &&
                 board[2][i] == symbol))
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

    bool is_win(const bgf::Player<char>& player) const override
    {
        return false;
    }

    bool is_draw(const bgf::Player<char>& player) const override
    {
        return n_moves == 9;
    }

};

#endif

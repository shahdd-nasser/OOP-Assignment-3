#ifndef MEMORY_XO_BOARD_H
#define MEMORY_XO_BOARD_H

#include "BoardGame_Framework.h"

class MemoryXOBoard : public bgf::Board<char> 
{
public:

    MemoryXOBoard() : Board(3, 3, ' ')
    {
    }

    bool update_board(const bgf::Move<char>& move) override
    {
        int row = move.get_x();
        int col = move.get_y();
        char symbol = move.get_symbol();

        if (row < 0 || row >= 3 || col < 0 || col >= 3)
            return false;

        if (board[row][col] != ' ')
            return false;

        if (symbol != 'X' && symbol != 'O')
            return false;

        board[row][col] = symbol;
        n_moves++;

        return true;
    }

    bool is_win(const bgf::Player<char>& player) const override
    {
        char symbol = player.get_symbol();

        for (int i = 0; i < 3; i++)
        {
            if (board[i][0] == symbol &&
                board[i][1] == symbol &&
                board[i][2] == symbol)
                return true;
        }

        for (int j = 0; j < 3; j++)
        {
            if (board[0][j] == symbol &&
                board[1][j] == symbol &&
                board[2][j] == symbol)
                return true;
        }

        if (board[0][0] == symbol &&
            board[1][1] == symbol &&
            board[2][2] == symbol)
            return true;

        if (board[0][2] == symbol &&
            board[1][1] == symbol &&
            board[2][0] == symbol)
            return true;

        return false;
    }

    bool is_draw(const bgf::Player<char>& player) const override
    {
        return n_moves == 9;
    }

    std::vector<std::vector<char>> get_display_matrix() const override
    {
        return std::vector<std::vector<char>>(3, std::vector<char>(3, ' '));
    }
};

#endif  
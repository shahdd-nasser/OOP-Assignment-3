
#ifndef DIAMOND_XO_GAME_H
#define DIAMOND_XO_GAME_H

#include "BoardGame_Framework.h"

class DiamondXOBoard : public bgf::Board<char>
{
public:

    // Constructor
    DiamondXOBoard()
        : bgf::Board<char>(5, 5, ' ')
    {
    }

    // Check whether a cell belongs to the diamond
    bool is_valid_cell(int row, int col) const
    {
        return row + col >= 2 &&
               row + col <= 6 &&
               row - col <= 2 &&
               col - row <= 2;
    }

    // Update the board
    bool update_board(const bgf::Move<char>& move) override
    {
        int row = move.get_x();
        int col = move.get_y();
        char symbol = move.get_symbol();

        // Check boundaries
        if (row < 0 || row >= 5 || col < 0 || col >= 5)
            return false;

        // Check diamond shape
        if (!is_valid_cell(row, col))
            return false;

        // Check if cell is empty
        if (board[row][col] != ' ')
            return false;

        // Check player symbol
        if (symbol != 'X' && symbol != 'O')
            return false;

        board[row][col] = symbol;
        n_moves++;

        return true;
    }

    // Check a line of a specific length
    bool check_line(int row, int col, int dr, int dc,
                    char symbol, int length) const
    {
        for (int i = 0; i < length; i++)
        {
            int r = row + i * dr;
            int c = col + i * dc;

            if (!in_bounds(r, c) ||
                !is_valid_cell(r, c) ||
                board[r][c] != symbol)
            {
                return false;
            }
        }

        return true;
    }

    // Check winning condition
    bool is_win(const bgf::Player<char>& player) const override
    {
        char symbol = player.get_symbol();

        // Four possible directions
        int dr[4] = {0, 1, 1, 1};
        int dc[4] = {1, 0, 1, -1};

        bool has_three[4] = {false, false, false, false};
        bool has_four[4] = {false, false, false, false};

        // Check every starting position
        for (int row = 0; row < 5; row++)
        {
            for (int col = 0; col < 5; col++)
            {
                if (!is_valid_cell(row, col))
                    continue;

                for (int d = 0; d < 4; d++)
                {
                    if (check_line(row, col, dr[d], dc[d],
                                   symbol, 3))
                    {
                        has_three[d] = true;
                    }

                    if (check_line(row, col, dr[d], dc[d],
                                   symbol, 4))
                    {
                        has_four[d] = true;
                    }
                }
            }
        }

        // Lines must have different directions
        for (int i = 0; i < 4; i++)
        {
            for (int j = 0; j < 4; j++)
            {
                if (i != j && has_three[i] && has_four[j])
                    return true;
            }
        }

        return false;
    }

    // Check draw condition
    bool is_draw(const bgf::Player<char>& player) const override
    {
        return n_moves == 13;
    }
};

#endif

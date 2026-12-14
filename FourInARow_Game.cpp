#include "FourInARow_Game.h"
#include <iostream>
#include <limits>
#include <string>

FourInARowBoard::FourInARowBoard() : bgf::Board<char>(6, 7, BLANK) {}

bool FourInARowBoard::update_board(const bgf::Move<char>& move) {
    int col = move.get_y();
    char symbol = move.get_symbol();

    if (col < 0 || col >= columns || (symbol != 'X' && symbol != 'O')) return false;

    for (int row = rows - 1; row >= 0; --row) {
        if (board[row][col] == BLANK) {
            board[row][col] = symbol;
            ++n_moves;
            return true;
        }
    }
    return false; 
}

bool FourInARowBoard::has_four(char symbol) const {
    const int dr[4] = {0, 1, 1, 1};
    const int dc[4] = {1, 0, 1, -1};

    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < columns; ++col) {
            if (board[row][col] != symbol) continue;

            for (int direction = 0; direction < 4; ++direction) {
                int end_row = row + 3 * dr[direction];
                int end_col = col + 3 * dc[direction];
                if (!in_bounds(end_row, end_col)) continue;

                bool match = true;
                for (int step = 1; step < 4; ++step) {
                    int r = row + step * dr[direction];
                    int c = col + step * dc[direction];
                    if (board[r][c] != symbol) {
                        match = false;
                        break;
                    }
                }
                if (match) return true;
            }
        }
    }
    return false;
}

bool FourInARowBoard::is_win(const bgf::Player<char>& player) const {
    return has_four(player.get_symbol());
}

bool FourInARowBoard::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    return n_moves == rows * columns && !has_four('X') && !has_four('O');
}

std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int col = 0; col < columns; ++col) {
        if (board[0][col] == BLANK) moves.emplace_back(0, col, symbol);
    }
    return moves;
}

FourInARowConsoleUI::FourInARowConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
FourInARowConsoleUI::setup_players() {
    std::string name_x, name_o;
    std::cout << "Enter Player X name: ";
    std::cin >> name_x;
    std::cout << "Enter Player O name: ";
    std::cin >> name_o;

    return {
        std::make_shared<bgf::Player<char>>(name_x, 'X', bgf::PlayerType::HUMAN),
        std::make_shared<bgf::Player<char>>(name_o, 'O', bgf::PlayerType::HUMAN)
    };
}

std::optional<bgf::Move<char>>
FourInARowConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int col;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), choose a column (0 to 6): ";

    while (!(std::cin >> col) || col < 0 || col > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid column. Choose a number from 0 to 6: ";
    }
    return bgf::Move<char>(0, col, player.get_symbol());
}

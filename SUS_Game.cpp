#include "SUS_Game.h"
#include <iostream>
#include <limits>
#include <string>

SUSBoard::SUSBoard() : bgf::Board<char>(3, 3, BLANK) {}

int SUSBoard::get_score(char symbol) const {
    if (symbol == 'S') return s_score;
    if (symbol == 'U') return u_score;
    return 0;
}

int SUSBoard::count_sus_created(int row, int col) const {
    const int dr[4] = {0, 1, 1, 1};
    const int dc[4] = {1, 0, 1, -1};
    int count = 0;

    for (int direction = 0; direction < 4; ++direction) {
        for (int position = 0; position < 3; ++position) {
            int start_row = row - position * dr[direction];
            int start_col = col - position * dc[direction];
            int end_row = start_row + 2 * dr[direction];
            int end_col = start_col + 2 * dc[direction];

            if (!in_bounds(start_row, start_col) || !in_bounds(end_row, end_col))
                continue;

            char first = board[start_row][start_col];
            char middle = board[start_row + dr[direction]][start_col + dc[direction]];
            char last = board[end_row][end_col];

            if (first == 'S' && middle == 'U' && last == 'S') ++count;
        }
    }
    return count;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int row = move.get_x();
    int col = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(row, col) || board[row][col] != BLANK ||
        (symbol != 'S' && symbol != 'U')) return false;

    board[row][col] = symbol;
    ++n_moves;

    int completed = count_sus_created(row, col);
    
    if (symbol == 'S') s_score += completed;
    else u_score += completed;

    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves != 9) return false;
    char symbol = player.get_symbol();
    char other = (symbol == 'S') ? 'U' : 'S';
    return get_score(symbol) > get_score(other);
}

bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves != 9) return false;
    char symbol = player.get_symbol();
    char other = (symbol == 'S') ? 'U' : 'S';
    return get_score(symbol) < get_score(other);
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    return n_moves == 9 && s_score == u_score;
}

SUSConsoleUI::SUSConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
    std::string name1, name2;
    char first_symbol;

    std::cout << "Enter Player 1 name: ";
    std::cin >> name1;
    std::cout << "Player 1, choose S or U: ";

    while (!(std::cin >> first_symbol) ||
           (first_symbol != 'S' && first_symbol != 's' &&
            first_symbol != 'U' && first_symbol != 'u')) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Please enter S or U: ";
    }

    if (first_symbol == 's') first_symbol = 'S';
    if (first_symbol == 'u') first_symbol = 'U';

    std::cout << "Enter Player 2 name: ";
    std::cin >> name2;
    char second_symbol = (first_symbol == 'S') ? 'U' : 'S';

    std::cout << name1 << " uses " << first_symbol << " and "
              << name2 << " uses " << second_symbol << ".\n";

    return {
        std::make_shared<bgf::Player<char>>(name1, first_symbol, bgf::PlayerType::HUMAN),
        std::make_shared<bgf::Player<char>>(name2, second_symbol, bgf::PlayerType::HUMAN)
    };
}

std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int row, col;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0 to 2): ";

    while (!(std::cin >> row >> col) || row < 0 || row > 2 || col < 0 || col > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row and column from 0 to 2: ";
    }
    return bgf::Move<char>(row, col, player.get_symbol());
}

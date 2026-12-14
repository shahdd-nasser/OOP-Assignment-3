
#include "DiamondXO_Game.h"

// ==================================================
//                  DIAMOND BOARD
// ==================================================

// Constructor
DiamondXOBoard::DiamondXOBoard()
    : bgf::Board<char>(5, 5, ' ')
{
}

// Check whether a cell belongs to the diamond
bool DiamondXOBoard::is_valid_cell(int row, int col) const
{
    return row + col >= 2 &&
           row + col <= 6 &&
           row - col <= 2 &&
           col - row <= 2;
}

// Validate and update a player's move
bool DiamondXOBoard::update_board(const bgf::Move<char>& move)
{
    int row = move.get_x();
    int col = move.get_y();
    char symbol = move.get_symbol();

    // Check board boundaries
    if (!in_bounds(row, col))
        return false;

    // Check diamond boundaries
    if (!is_valid_cell(row, col))
        return false;

    // Check whether the cell is empty
    if (board[row][col] != ' ')
        return false;

    // Check player symbol
    if (symbol != 'X' && symbol != 'O')
        return false;

    board[row][col] = symbol;
    n_moves++;

    return true;
}

// Check a continuous line of a specific length
bool DiamondXOBoard::check_line(
    int row, int col, int dr, int dc,
    char symbol, int length) const
{
    for (int i = 0; i < length; i++)
    {
        int r = row + i * dr;
        int c = col + i * dc;

        if (!in_bounds(r, c))
            return false;

        if (!is_valid_cell(r, c))
            return false;

        if (board[r][c] != symbol)
            return false;
    }

    return true;
}

// Check the winning condition
bool DiamondXOBoard::is_win(
    const bgf::Player<char>& player) const
{
    char symbol = player.get_symbol();

    // Horizontal, vertical, diagonal down-right,
    // and diagonal down-left
    int dr[4] = {0, 1, 1, 1};
    int dc[4] = {1, 0, 1, -1};

    bool has_three[4] = {false, false, false, false};
    bool has_four[4] = {false, false, false, false};

    // Search the entire board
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

    // A line of 3 and a line of 4
    // must have different directions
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
bool DiamondXOBoard::is_draw(
    const bgf::Player<char>& player) const
{
    // The selected diamond layout has 13 playable cells
    return n_moves == 13;
}


// ==================================================
//                  CONSOLE UI
// ==================================================

// Constructor
DiamondXOConsoleUI::DiamondXOConsoleUI()
    : bgf::ConsoleUI<char>(3)
{
}

// Create the two human players
std::array<std::shared_ptr<bgf::Player<char>>, 2>
DiamondXOConsoleUI::setup_players()
{
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    std::string name1 = prompt_player_name("Player 1");

    players[0] = std::make_shared<bgf::Player<char>>(
        name1, 'X', bgf::PlayerType::HUMAN
    );

    std::string name2 = prompt_player_name("Player 2");

    players[1] = std::make_shared<bgf::Player<char>>(
        name2, 'O', bgf::PlayerType::HUMAN
    );

    return players;
}

// Get a move from the current player
std::optional<bgf::Move<char>>
DiamondXOConsoleUI::get_human_move(
    const bgf::Player<char>& player)
{
    int row, col;

    std::cout << player.get_name()
              << " (" << player.get_symbol()
              << "), enter row and column (0-4): ";

    if (!(std::cin >> row >> col))
    {
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );

        return std::nullopt;
    }

    return bgf::Move<char>(
        row, col, player.get_symbol()
    );
}

// Display the board in a diamond shape
void DiamondXOConsoleUI::display_board_matrix(
    const std::vector<std::vector<char>>& matrix) const
{
    if (matrix.size() != 5 || matrix[0].size() != 5)
        return;

    std::cout << "\n       DIAMOND TIC-TAC-TOE\n\n";

    std::cout << "Columns:  0   1   2   3   4\n\n";

    for (int row = 0; row < 5; row++)
    {
        std::cout << "Row " << row << " ";

        // Indentation creates the diamond shape
        int indentation = (2 - std::min(row, 4 - row)) * 6;

        std::cout << std::string(indentation, ' ');

        for (int col = 0; col < 5; col++)
        {
            bool valid =
                row + col >= 2 &&
                row + col <= 6 &&
                row - col <= 2 &&
                col - row <= 2;

            if (valid)
            {
                std::cout << "["
                          << matrix[row][col]
                          << "] ";
            }
            else
            {
                std::cout << "    ";
            }
        }

        std::cout << "\n";
    }

    std::cout << std::endl;
}

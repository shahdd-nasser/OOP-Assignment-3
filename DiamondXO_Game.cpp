
#include "DiamondXO_Game.h"

// ==================================================
//                  DIAMOND BOARD
// ==================================================

// Constructor
// The matrix is 7x7, but only 25 cells are playable.
DiamondXOBoard::DiamondXOBoard()
    : bgf::Board<char>(7, 7, ' ')
{
}


// Check whether a cell belongs to the diamond
bool DiamondXOBoard::is_valid_cell(int row, int col) const
{
    if (!in_bounds(row, col))
        return false;

    int row_distance = (row > 3) ? row - 3 : 3 - row;
    int col_distance = (col > 3) ? col - 3 : 3 - col;

    return row_distance + col_distance <= 3;
}


// Validate and update a player's move
bool DiamondXOBoard::update_board(const bgf::Move<char>& move)
{
    int row = move.get_x();
    int col = move.get_y();
    char symbol = move.get_symbol();

    // Check board boundaries and diamond shape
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
    int row, int col,
    int dr, int dc,
    char symbol, int length) const
{
    for (int i = 0; i < length; i++)
    {
        int r = row + i * dr;
        int c = col + i * dc;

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

    // Four possible directions:
    // 0 = Horizontal
    // 1 = Vertical
    // 2 = Diagonal down-right
    // 3 = Diagonal down-left

    int dr[4] = {0, 1, 1, 1};
    int dc[4] = {1, 0, 1, -1};

    // Store the positions of every valid line of 3 and 4
    struct Line
    {
        int direction;
        std::vector<std::pair<int, int>> cells;
    };

    std::vector<Line> threeLines;
    std::vector<Line> fourLines;

    // Search the entire diamond
    for (int row = 0; row < 7; row++)
    {
        for (int col = 0; col < 7; col++)
        {
            if (!is_valid_cell(row, col))
                continue;

            for (int d = 0; d < 4; d++)
            {
                // Check for a line of 3
                if (check_line(row, col, dr[d], dc[d],
                               symbol, 3))
                {
                    Line line;
                    line.direction = d;

                    for (int i = 0; i < 3; i++)
                    {
                        line.cells.push_back({
                            row + i * dr[d],
                            col + i * dc[d]
                        });
                    }

                    threeLines.push_back(line);
                }

                // Check for a line of 4
                if (check_line(row, col, dr[d], dc[d],
                               symbol, 4))
                {
                    Line line;
                    line.direction = d;

                    for (int i = 0; i < 4; i++)
                    {
                        line.cells.push_back({
                            row + i * dr[d],
                            col + i * dc[d]
                        });
                    }

                    fourLines.push_back(line);
                }
            }
        }
    }

    // Compare every line of 3 with every line of 4
    for (const Line& three : threeLines)
    {
        for (const Line& four : fourLines)
        {
            // The two lines must have different directions
            if (three.direction == four.direction)
                continue;

            // Count shared cells
            int shared_cells = 0;

            for (const auto& cell3 : three.cells)
            {
                for (const auto& cell4 : four.cells)
                {
                    if (cell3 == cell4)
                    {
                        shared_cells++;
                    }
                }
            }

            // The lines may share one common mark,
            // but must not overlap in more than one cell.
            if (shared_cells <= 1)
                return true;
        }
    }

    return false;
}


// Check draw condition
bool DiamondXOBoard::is_draw(
    const bgf::Player<char>& player) const
{
    return n_moves == 25;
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

    std::cout << "\n" << player.get_name()
              << " (" << player.get_symbol()
              << "), enter row and column (0-6): ";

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
    if (matrix.size() != 7 || matrix[0].size() != 7)
        return;

    std::cout << "\n       DIAMOND TIC-TAC-TOE\n\n";

    std::cout << "      ";

    for (int col = 0; col < 7; col++)
    {
        std::cout << std::setw(4) << col;
    }

    std::cout << "\n\n";

    for (int row = 0; row < 7; row++)
    {
        std::cout << std::setw(2) << row << "    ";

        for (int col = 0; col < 7; col++)
        {
            int row_distance = (row > 3) ? row - 3 : 3 - row;
int col_distance = (col > 3) ? col - 3 : 3 - col;

if (row_distance + col_distance <= 3)
            {
                std::string cell =
                    "[" + std::string(1, matrix[row][col]) + "]";

                std::cout << std::setw(4) << cell;
            }
            else
            {
                std::cout << std::setw(4) << " ";
            }
        }

        std::cout << "\n";
    }

    std::cout << std::endl;
}
 
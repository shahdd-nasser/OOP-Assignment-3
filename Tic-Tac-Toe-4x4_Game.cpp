#include "Tic-Tac-Toe-4x4_Game.h"
#include <iostream>
#include <limits>

TicTacToeBoard::TicTacToeBoard()
: bgf::Board<char>(4, 4, BLANK)
{
    board[0] = { 'O', 'X', 'O', 'X' };
    board[3] = { 'X', 'O', 'X', 'O' };
}
bool TicTacToeBoard::update_board(const bgf::Move<char>& move)
{
    int to_x = move.get_x();
    int to_y = move.get_y();
    int from_x = *move.get_from_x();
    int from_y = *move.get_from_y();
    char sym = move.get_symbol();

    if (!in_bounds(from_x, from_y) || !in_bounds(to_x, to_y)) return false;
    if (board[from_x][from_y] != sym || board[to_x][to_y] != BLANK) return false;

    int dist = std::abs(to_x - from_x) + std::abs(to_y - from_y);
    if (dist != 1) return false;

    board[from_x][from_y] = BLANK;
    board[to_x][to_y] = sym;
    ++n_moves;
    return true;
}
bool TicTacToeBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c <= 1; ++c) {
            if (board[r][c] == s && board[r][c + 1] == s && board[r][c + 2] == s)
                return true;
        }
    }

    for (int c = 0; c < 4; ++c) {
        for (int r = 0; r <= 1; ++r) {
            if (board[r][c] == s && board[r + 1][c] == s && board[r + 2][c] == s)
                return true;
        }
    }

    for (int r = 0; r <= 1; ++r) {
        for (int c = 0; c <= 1; ++c) {
            if (board[r][c] == s && board[r + 1][c + 1] == s && board[r + 2][c + 2] == s)
                return true;
            if (board[r][c + 2] == s && board[r + 1][c + 1] == s && board[r + 2][c] == s)
                return true;
        }
    }

    return false;
}
bool TicTacToeBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves >= 40;
}
bool TicTacToeBoard:: undo_move(const bgf::Move<char>& move)
{
    int from_x = *move.get_from_x();
    int from_y = *move.get_from_y();
    int to_x = move.get_x();
    int to_y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(from_x, from_y) || !in_bounds(to_x, to_y)) return false;
    if (board[to_x][to_y] != sym || board[from_x][from_y] != BLANK) return false;

    board[to_x][to_y] = BLANK;
    board[from_x][from_y] = sym;
    --n_moves;
    return true;
}
std::unique_ptr<bgf::Board<char>> TicTacToeBoard::clone() const {
    return std::make_unique<TicTacToeBoard>(*this);
}
std::vector<bgf::Move<char>> TicTacToeBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int from_x = 0; from_x < 4; ++from_x) {
        for (int from_y = 0; from_y < 4; ++from_y) {
            if (board[from_x][from_y] != symbol) {
                continue;
            }

            for (int to_x = 0; to_x < 4; ++to_x) {
                for (int to_y = 0; to_y < 4; ++to_y) {
                    if (board[to_x][to_y] != BLANK) {
                        continue;
                    }

                    int dx = std::abs(to_x - from_x);
                    int dy = std::abs(to_y - from_y);

                    bool is_up = (dx == 1 && dy == 0 && to_x < from_x);
                    bool is_down = (dx == 1 && dy == 0 && to_x > from_x);
                    bool is_left = (dx == 0 && dy == 1 && to_y < from_y);
                    bool is_right = (dx == 0 && dy == 1 && to_y > from_y);

                    if (is_up || is_down || is_left || is_right) {
                        moves.push_back(bgf::Move<char>(to_x, to_y, symbol, from_x, from_y));
                    }
                }
            }
        }
    }

    return moves;
}
TicTacToeMinimaxPlayer::TicTacToeMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char TicTacToeMinimaxPlayer::other_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

bool TicTacToeMinimaxPlayer::has_won(const bgf::Board<char>& board, char who) const {
    bgf::Player<char> temp_player("temp", who, bgf::PlayerType::HUMAN);
    return board.is_win(temp_player);
}

int TicTacToeMinimaxPlayer::minimax(bgf::Board<char>& board, int depth, char whose_turn) const {
    if (has_won(board, symbol))         return 10 - depth;
    if (has_won(board, other_symbol())) return depth - 10;
    if (depth >= MAX_DEPTH)             return 0;

    auto moves = board.get_valid_moves(whose_turn);
    if (moves.empty()) return 0;

    bool my_turn = (whose_turn == symbol);
    int best_score = my_turn ? -1000 : 1000;

    for (const auto& move : moves) {
        board.update_board(move);
        char next_turn = my_turn ? other_symbol() : symbol;
        int score = minimax(board, depth + 1, next_turn);
        board.undo_move(move);

        if (my_turn && score > best_score)  best_score = score;
        if (!my_turn && score < best_score) best_score = score;
    }
    return best_score;
}

std::optional<bgf::Move<char>> TicTacToeMinimaxPlayer::choose_move() {
    const bgf::Board<char>* real_board = get_board_ptr();
    if (!real_board) return std::nullopt;

    auto practice_board = real_board->clone();
    if (!practice_board) return std::nullopt;

    int best_score = -1000;
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : practice_board->get_valid_moves(symbol)) {
        practice_board->update_board(move);
        int score = minimax(*practice_board, 1, other_symbol());
        practice_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}

TicTacToeConsoleUI::TicTacToeConsoleUI()
    : bgf::ConsoleUI<char>(4) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> TicTacToeConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
            case bgf::PlayerType::AI:
                return std::make_shared<TicTacToeMinimaxPlayer>(name, symbol);;
            case bgf::PlayerType::HUMAN:
            default:
                return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> TicTacToeConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int from_x, from_y, to_x, to_y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter Original x Original y New x New y (0 to 3): ";

    while (!(std::cin >> from_x >> from_y >> to_x >> to_y) ||
           from_x < 0 || from_x > 3 || from_y < 0 || from_y > 3 ||
           to_x < 0 || to_x > 3 || to_y < 0 || to_y > 3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter four numbers between 0 and 3: ";
           }

    return bgf::Move<char>(to_x, to_y, player.get_symbol(), from_x, from_y);
}

#include "FiveByFiveXO_Game.h"
#include <algorithm>
#include <limits>
#include <iostream>


FiveByFiveXOBoard::FiveByFiveXOBoard() : bgf::Board<char>(5, 5, BLANK){}

bool FiveByFiveXOBoard::update_board(const bgf::Move<char>& move){
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if(!in_bounds(x,y) || board[x][y] != BLANK){
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool FiveByFiveXOBoard::undo_move(const bgf::Move<char>& move){
    int x = move.get_x();
    int y = move.get_y();

     if(!in_bounds(x,y) || board[x][y] == BLANK){
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

int FiveByFiveXOBoard::count_three(char symbol) const{
    int count = 0;

    for(int i = 0; i<5; i++){
        for(int j = 0; j<3 ;j++){
            if(board[i][j]==symbol && board[i][j+1]==symbol && board[i][j+2]==symbol){
                count++;
            }
        }
    }
    for(int i = 0; i<3; i++){
        for(int j = 0; j<5 ;j++){
            if(board[i][j]==symbol && board[i+1][j]==symbol && board[i+2][j]==symbol){
                count++;
            }
        }
    }
    for(int i = 0 ; i<3; i++){
        for(int j = 0 ; j<3 ; j++){
            if (board[i][j]==symbol && board[i+1][j+1]==symbol && board[i+2][j+2]==symbol){
                count++;
            }
        }
    }
    for(int i = 0 ; i<3; i++){
        for(int j = 4 ; j>=2 ; j--){
            if (board[i][j]==symbol && board[i+1][j-1]==symbol && board[i+2][j-2]==symbol){
                count++;
            }
        }
    }

   return count;
}

bool FiveByFiveXOBoard::is_win(const bgf::Player<char>& player) const{
    if(n_moves < MAX_MOVES){
        return false;
    }

    char sym = player.get_symbol();
    char opp_sym = (sym =='X')? 'O' : 'X';
    
    int sym_score = count_three(sym);
    int opp_score = count_three(opp_sym);

    return sym_score > opp_score;
}

bool FiveByFiveXOBoard::is_lose(const bgf::Player<char>& player) const{
    if(n_moves < MAX_MOVES){
        return false;
    }

    char sym = player.get_symbol();
    char opp_sym = (sym =='X')? 'O' : 'X';
    
    int sym_score = count_three(sym);
    int opp_score = count_three(opp_sym);

    return sym_score < opp_score;
}

bool FiveByFiveXOBoard::is_draw(const bgf::Player<char>& player) const{
    return n_moves == MAX_MOVES && !is_win(player) && !is_lose(player);
}

std::unique_ptr<bgf::Board<char>> FiveByFiveXOBoard::clone() const {
    return std::make_unique<FiveByFiveXOBoard>(*this);
}

std::vector<bgf::Move<char>> FiveByFiveXOBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(MAX_MOVES - n_moves);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

FiveByFiveXOMinimaxPlayer::FiveByFiveXOMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char FiveByFiveXOMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int FiveByFiveXOMinimaxPlayer::evaluate(const FiveByFiveXOBoard& board) const {
    char me = this->symbol;
    char opp = opponent_symbol();

    int score = (board.count_three(me) - board.count_three(opp)) * 100;

    static constexpr int center_bonus[5][5] = {
        {1, 2, 3, 2, 1},
        {2, 4, 6, 4, 2},
        {3, 6, 8, 6, 3},
        {2, 4, 6, 4, 2},
        {1, 2, 3, 2, 1}
    };

    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 5; ++j) {
            char cell = board.get_cell(i, j);

            if (cell == me)
                score += center_bonus[i][j];
            else if (cell == opp)
                score -= center_bonus[i][j];
        }
    }

    auto count_two_open = [&](char sym) {
        int threats = 0;

        auto check_window = [&](char a, char b, char c) {
            int s = (a == sym) + (b == sym) + (c == sym);
            int e = (a == ' ') + (b == ' ') + (c == ' ');

            if (s == 2 && e == 1)
                threats++;
        };

        for (int i = 0; i < 5; ++i) {
            for (int j = 0; j < 3; ++j) {
                check_window(board.get_cell(i, j),
                             board.get_cell(i, j + 1),
                             board.get_cell(i, j + 2));

                check_window(board.get_cell(j, i),
                             board.get_cell(j + 1, i),
                             board.get_cell(j + 2, i));
            }
        }

        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                check_window(board.get_cell(i, j),
                             board.get_cell(i + 1, j + 1), 
                             board.get_cell(i + 2, j + 2));
            }

            for (int j = 4; j >= 2; --j) {
                check_window(board.get_cell(i, j),
                             board.get_cell(i + 1, j - 1),
                             board.get_cell(i + 2, j - 2));
            }
        }

        return threats;
    };

    score += (count_two_open(me) - count_two_open(opp)) * 15;

    return score;
}

int FiveByFiveXOMinimaxPlayer::minimax( 
    bgf::Board<char>& 
    sim_board, 
    int depth, 
    int max_depth, int alpha,
    int beta,
    bool is_maximizing) const {

    bgf::Player<char> self_probe(
        this->name, this->symbol, bgf::PlayerType::AI
    );

    bgf::Player<char> opp_probe(
        "Opponent", opponent_symbol(), bgf::PlayerType::HUMAN
    );

    if (sim_board.is_win(self_probe))
        return 10000 - depth;

    if (sim_board.is_win(opp_probe))
        return depth - 10000;

    if (sim_board.is_draw(self_probe))
        return 0;

    if (depth >= max_depth) {
        const auto* b5 = dynamic_cast<const FiveByFiveXOBoard*>(&sim_board);
        return b5 ? evaluate(*b5) : 0;
    }

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();

        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);

            int score = minimax(
                sim_board, depth + 1, max_depth,
                alpha, beta, false
            );

            sim_board.undo_move(move);

            best_score = std::max(best_score, score);
            alpha = std::max(alpha, best_score);

            if (beta <= alpha)
                break;
        }

        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();

        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);

            int score = minimax(
                sim_board, depth + 1, max_depth,
                alpha, beta, true
            );

            sim_board.undo_move(move);

            best_score = std::min(best_score, score);
            beta = std::min(beta, best_score);

            if (beta <= alpha)
                break;
        }

        return best_score;
    }
}

std::optional<bgf::Move<char>> FiveByFiveXOMinimaxPlayer::choose_move() {

    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board)
        return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board)
        return std::nullopt;

    std::vector<bgf::Move<char>> candidates =
        sim_board->get_valid_moves(this->symbol);

    if (candidates.empty())
        return std::nullopt;

    int empty_cells = static_cast<int>(candidates.size());
    int max_depth = (empty_cells <= 10) ? 10 : 4;

    int best_score = std::numeric_limits<int>::min();
    std::vector<bgf::Move<char>> best_moves;

    int alpha = std::numeric_limits<int>::min();
    int beta = std::numeric_limits<int>::max();
    for (const auto& move : candidates) {

        sim_board->update_board(move);

        int score = minimax(
            *sim_board, 0, max_depth,
            alpha, beta, false
        );

        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_moves.clear();
            best_moves.push_back(move);
        }
        else if (score == best_score) {
            best_moves.push_back(move);
        }
    }

    if (best_moves.empty())
        return std::nullopt;

    int index = tie_counter % static_cast<int>(best_moves.size());
    tie_counter++;

    return best_moves[index];
}

FiveByFiveXOConsoleUI::FiveByFiveXOConsoleUI(): bgf::ConsoleUI<char>(3){}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FiveByFiveXOConsoleUI::setup_players(){
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
       std::string name = prompt_player_name(label);
       bgf::PlayerType type = prompt_player_type(label);

       switch(type){
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<FiveByFiveXOMinimaxPlayer>(name, symbol);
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

std::optional<bgf::Move<char>> FiveByFiveXOConsoleUI::get_human_move(const bgf::Player<char>& player){
    int x, y;
    std::cout << "\n" << player.get_name() << "(" << player.get_symbol() 
              << "), enter x and y (0 to 4): ";

    while(!(std::cin>>x>>y)|| x<0 || x>4 || y<0 || y>4){
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }
    
    return bgf::Move<char>(x, y, player.get_symbol());
}
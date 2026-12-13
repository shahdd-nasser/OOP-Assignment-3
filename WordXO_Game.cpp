#include "WordXO_Game.h"
#include <limits>
#include <fstream>
#include <cctype>
#include <algorithm>
#include <iostream>

WordXOBoard::WordXOBoard() : bgf::Board<char>(3, 3, BLANK){
    std::ifstream file("dic.txt");
    std::string word;
    while(file >> word){
        for (char& c : word){
           c = std::toupper(static_cast<unsigned char>(c));
        }
        dictionary.push_back(word);
    }
    std::sort(dictionary.begin(), dictionary.end());
}

bool WordXOBoard::search_word(const std::string& word) const{
    std::string rev_word(word.rbegin(), word.rend());

   return std::binary_search(dictionary.begin(), dictionary.end(), word) ||
          std::binary_search(dictionary.begin(), dictionary.end(), rev_word);
}

bool WordXOBoard::update_board(const bgf::Move<char>& move){
    int x = move.get_x();
    int y = move.get_y();
    char letter = move.get_symbol();

    if(!in_bounds(x,y) || board[x][y] != BLANK){
        return false;
    }

    if(!std::isalpha(static_cast<unsigned char>(letter))){
       return false;
    }

    board[x][y] = std::toupper(static_cast<unsigned char>(letter));
    ++n_moves;
    return true;
}

bool WordXOBoard::undo_move(const bgf::Move<char>& move){
    int x = move.get_x();
    int y = move.get_y();

    if(!in_bounds(x,y) || board[x][y] == BLANK){
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool WordXOBoard::is_win(const bgf::Player<char>&) const{
    std::string word;

    for(int i = 0; i<3; i++){
        if((board[i][0] != BLANK && board[i][1] != BLANK && board[i][2] != BLANK)){
            word = {board[i][0], board[i][1], board[i][2]};
            if(search_word(word)) 
                return true;
        }
    }
    for(int j = 0; j<3; j++){
        if((board[0][j] != BLANK && board[1][j]!=BLANK && board[2][j]!=BLANK)){
            word = {board[0][j], board[1][j], board[2][j]};
            if(search_word(word)) 
                return true;
        }
    }
    if((board[0][0] != BLANK && board[1][1] != BLANK && board[2][2] != BLANK)){
        word = {board[0][0], board[1][1], board[2][2]};
        if(search_word(word)) 
            return true;
    }
    if((board[0][2] != BLANK && board[1][1] != BLANK && board[2][0] != BLANK)){
        word = {board[0][2], board[1][1], board[2][0]};
        if(search_word(word)) 
            return true;
    }

    return false;
}

bool WordXOBoard::is_draw(const bgf::Player<char>& player)const{
    return n_moves==9 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> WordXOBoard::clone() const {
    return std::make_unique<WordXOBoard>(*this);
}

std::vector<bgf::Move<char>> WordXOBoard::get_valid_moves(char) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve((9 - n_moves)*26);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                for(char c = 'A'; c <= 'Z'; c++){
                    moves.emplace_back(i, j, c);
                } 
            }
        }
    }
    return moves;
}

WordXOMinimaxPlayer::WordXOMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI){}

bool WordXOMinimaxPlayer::can_form_word_with_blank(const WordXOBoard& board, char a, char b, char c) const{
    int blanks = (a == ' ') + (b == ' ') + (c == ' ');
    if (blanks != 1){
        return false;
    }
    for (char ch = 'A'; ch <= 'Z'; ++ch){
        std::string candidate = {(a == ' ') ? ch : a, (b == ' ') ? ch : b, (c == ' ') ? ch : c};
        if (board.search_word(candidate)){
            return true;
        }
    }
    return false;
}

int WordXOMinimaxPlayer::evaluate(const WordXOBoard& board) const{
    int threats = 0;

    for (int i = 0; i < 3; ++i){
        if (can_form_word_with_blank(board, board.get_cell(i, 0), board.get_cell(i, 1), board.get_cell(i, 2))){
            threats++;
        }
        if (can_form_word_with_blank(board, board.get_cell(0, i), board.get_cell(1, i), board.get_cell(2, i))){
            threats++;
        }
    }

    if (can_form_word_with_blank(board, board.get_cell(0, 0), board.get_cell(1, 1), board.get_cell(2, 2))){
        threats++;
    }
    if (can_form_word_with_blank(board, board.get_cell(0, 2), board.get_cell(1, 1), board.get_cell(2, 0))){
        threats++;
    }

    return threats;
}

std::vector<bgf::Move<char>> WordXOMinimaxPlayer::get_smart_moves(const WordXOBoard& board) const{
    std::vector<bgf::Move<char>> winning_moves;
    std::vector<bgf::Move<char>> threat_moves;
    std::vector<bgf::Move<char>> normal_moves;

    for (int i = 0; i < 3; ++i){
        for (int j = 0; j < 3; ++j){

            if (board.get_cell(i, j) != ' '){
                continue;
            }

            for (char ch = 'A'; ch <= 'Z'; ++ch) {
                char g[3][3];

                for (int r = 0; r < 3; ++r){
                    for (int c = 0; c < 3; ++c){
                        g[r][c] = board.get_cell(r, c);
                    }
                }

                g[i][j] = ch;

                std::string row_w = {g[i][0], g[i][1], g[i][2]};
                std::string col_w = {g[0][j], g[1][j], g[2][j]};
                std::string d1_w = {g[0][0], g[1][1], g[2][2]};
                std::string d2_w = {g[0][2], g[1][1], g[2][0]};

                bool is_winning = (row_w.find(' ') == std::string::npos && board.search_word(row_w)) ||
                                  (col_w.find(' ') == std::string::npos && board.search_word(col_w)) ||
                                  (i == j && d1_w.find(' ') == std::string::npos && board.search_word(d1_w)) ||
                                  (i + j == 2 && d2_w.find(' ') == std::string::npos && board.search_word(d2_w));

                bgf::Move<char> move(i, j, ch);

                if (is_winning){
                    winning_moves.push_back(move);
                    continue;
                }

                bool creates_threat = can_form_word_with_blank(board, g[i][0], g[i][1], g[i][2]) ||
                                      can_form_word_with_blank(board, g[0][j], g[1][j], g[2][j]) ||
                                      (i == j && can_form_word_with_blank(board, g[0][0], g[1][1], g[2][2])) ||
                                      (i + j == 2 && can_form_word_with_blank(board, g[0][2], g[1][1], g[2][0]));

                if (creates_threat){
                    threat_moves.push_back(move);
                } 
                else{
                    normal_moves.push_back(move);
                }
            }
        }
    }

    if (!winning_moves.empty()){
        return winning_moves;
    }

    threat_moves.insert(threat_moves.end(), normal_moves.begin(), normal_moves.end());

    return threat_moves;
}

int WordXOMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, int max_depth, int alpha, int beta, bool is_maximizing) const{
    bgf::Player<char> probe(this->name, this->symbol, bgf::PlayerType::AI);

    if (sim_board.is_win(probe)){
        return is_maximizing ? (depth - 10000) : (10000 - depth);
    }

    if (sim_board.is_draw(probe)){
        return 0;
    }

    const auto* word_board = dynamic_cast<const WordXOBoard*>(&sim_board);
    if (!word_board){
        return 0;
    }

    if (depth >= max_depth){
        int threats = evaluate(*word_board);
        return is_maximizing ? (threats * 50) : (-threats * 50);
    }

    auto moves = get_smart_moves(*word_board);

    if (is_maximizing){
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : moves) {
            sim_board.update_board(move);
            int score = minimax(sim_board, depth + 1, max_depth, alpha, beta, false);
            sim_board.undo_move(move);

            best_score = std::max(best_score, score);
            alpha = std::max(alpha, best_score);
            if (beta <= alpha) 
                break;
        }
        return best_score;
    } 
    else{
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : moves) {
            sim_board.update_board(move);
            int score = minimax(sim_board, depth + 1, max_depth, alpha, beta, true);
            sim_board.undo_move(move);

            best_score = std::min(best_score, score);
            beta = std::min(beta, best_score);
            if (beta <= alpha) 
                break;
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> WordXOMinimaxPlayer::choose_move(){
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board){
        return std::nullopt;
    }

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    auto* word_board = dynamic_cast<WordXOBoard*>(sim_board.get());
    if (!word_board){
        return std::nullopt;
    }

    auto candidates = get_smart_moves(*word_board);
    if (candidates.empty()){
        return std::nullopt;
    } 

    int empty_cells = 9 - word_board->get_n_moves();
    int max_depth = (empty_cells <= 6) ? 3 : 2;
    int best_score = std::numeric_limits<int>::min();
    int alpha = std::numeric_limits<int>::min();
    int beta = std::numeric_limits<int>::max();
    std::vector<bgf::Move<char>> best_moves;

    for (const auto& move : candidates){
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, max_depth, alpha, beta, false);
        sim_board->undo_move(move);

        if (score > best_score){
            best_score = score;
            best_moves.clear();
            best_moves.push_back(move);
            alpha = best_score;

            if (best_score >= 9000) 
                break;
        } 
        else if (score == best_score){
            best_moves.push_back(move);
        }
    }

    if (best_moves.empty()){
        return std::nullopt;
    }
    
    int index = tie_counter % static_cast<int>(best_moves.size());
    tie_counter++;
    return best_moves[index];
}

WordXOConsoleUI::WordXOConsoleUI(): bgf::ConsoleUI<char>(3){}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordXOConsoleUI::setup_players(){
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
       std::string name = prompt_player_name(label);
       bgf::PlayerType type = prompt_player_type(label);

       switch(type){
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<WordXOMinimaxPlayer>(name,symbol); 
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name,symbol, bgf::PlayerType::HUMAN);               
       }
    };

    return {
        create_player("Player 1", '1'),
        create_player("Player 2", '2')
    };
}

std::optional<bgf::Move<char>> WordXOConsoleUI::get_human_move(const bgf::Player<char>& player){
    int x, y;
    char letter;

    std::cout << "\n" << player.get_name() << ", enter x and y (0 to 2): ";
    while(!(std::cin>>x>>y)|| x<0 || x>2 || y<0 || y>2){
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    std::cout << "Enter a letter (A to Z): ";
    while(!(std::cin>>letter)||!std::isalpha(static_cast<unsigned char>(letter))){
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter a single letter (A to Z): ";
    }
    
    letter = static_cast<char>(std::toupper(static_cast<unsigned char>(letter)));
    return bgf::Move<char>(x, y, letter);
}

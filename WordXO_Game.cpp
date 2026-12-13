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

WordXOConsoleUI::WordXOConsoleUI(): bgf::ConsoleUI<char>(3){}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordXOConsoleUI::setup_players(){
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
       std::string name = prompt_player_name(label);
       bgf::PlayerType type = prompt_player_type(label);

       switch(type){
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<bgf::RandomPlayer<char>>(name,symbol); //temporary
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



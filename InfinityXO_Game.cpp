
#include "InfinityXO_Game.h"
using namespace bgf;
using namespace std;

InfinityXOBoard::InfinityXOBoard(): Board<char>(3, 3, BLANK){}

bool InfinityXOBoard::update_board (const Move<char>& move ){
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = symbol;
    n_moves++;

    move_history.push_back({x , y});
    
    if(move_history.size()> MAX_MARKS){

        auto oldX = move_history.front().first;
        auto oldY = move_history.front().second;
        move_history.pop_front();
        board[oldX][oldY]= BLANK;
    }

    return true;
}

bool InfinityXOBoard::is_win(const Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 3; ++i) {

        if((board[i][0]==s && board[i][1]==s && board[i][2]==s) || 
           (board[0][i]==s && board[1][i]==s && board[2][i]==s)){
            return true;
        }
    }

    if ((board[0][0]==s && board[1][1]==s && board[2][2]==s) ||
        (board[0][2]==s && board[1][1]==s && board[2][0]==s)){
        
            return true;
    }
    return false;
}

bool InfinityXOBoard::is_draw(const Player<char>& player) const {
    return false;
}

vector<Move<char>> InfinityXOBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {

                Move<char> m(i, j, symbol);
                moves.push_back(m);
            }
        }
    }
    return moves;
}
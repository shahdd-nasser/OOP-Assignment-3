#include "BoardGame_Framework.h"
#include "InfinityXO_Game.h"
//#include "MemoryXO_Game.h"
#include <memory>
#include <limits>
#include <iostream>

using namespace std;

void play_InfinityXO(){

    auto ui = make_shared<InfinityXOConsoleUI>();
    auto board = make_shared<InfinityXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

/*void play_MemoryXO(){

    auto ui = make_shared<MemoryXOConsoleUI>();
    auto board = make_shared<MemoryXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
*/
int main(){

    int choice = -1;
    do{
        cout << "\n============================\n"
             << "        Board Games Menu       "
             << "\n============================\n"
             << "1. Infinity X-O\n"
             << "2. Memory X-O\n"
             << "0. Exit\n"
             << "Choose a game: ";
        
        if(!(cin>>choice)){
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch(choice){
        case 1:
            play_InfinityXO();
            break;
        case 2:
            //play_MemoryXO();
            break;
        case 0:
            break;
        default:
            cout << "Invalid choice! Please try again.\n";
            break;      
        }
    }
    while(choice!=0);

    return 0;
}

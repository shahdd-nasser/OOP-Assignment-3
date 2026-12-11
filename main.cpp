#include "BoardGame_Framework.h"
#include "FiveByFiveXO_Game.h"
#include "InfinityXO_Game.h"
#include "MemoryXO_Game.h"
#include <memory>
#include <limits>
#include <iostream>

using namespace std;

template <typename BoardType, typename UIType>
void play_game(){
    auto ui = make_shared<UIType>();
    auto board = make_shared<BoardType>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}



int main(){

    int choice;
    do{
        cout << "\n==========================\n"
             << "     Board Games Menu"
             << "\n==========================\n"
             << "03. 5x5 X-O\n"
             << "09. Infinity X-O\n"
             << "10. Memory X-O\n"
             << "00. Exit\n"
             << "Choose a game: ";
        
        if(!(cin>>choice)){
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = -1;
            continue;
        }

        switch(choice){
        case 3:
            play_game<FiveByFiveXOBoard, FiveByFiveXOConsoleUI>();
            break;
        case 9:
            play_game<InfinityXOBoard, InfinityXOConsoleUI>();
            break;
        case 10:
            play_game<MemoryXOBoard, MemoryXOConsoleUI>();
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

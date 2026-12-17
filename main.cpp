#include "BoardGame_Framework.h"
#include "FiveByFiveXO_Game.h"
#include "WordXO_Game.h"
#include "InfinityXO_Game.h"
#include "MemoryXO_Game.h"
#include "NumericalXO_Game.h"
#include "Tic-Tac-Toe-4x4_Game.h"
#include "Pyramid-Tic-Tac-Toe_Game.h"
#include "FourInARow_Game.h"
#include "DiamondXO_Game.h"
#include "MisereXO_Game.h"
#include "SUS_Game.h"
#include <memory>
#include <limits>
#include <iostream>

using namespace std;

template <typename BoardType, typename UIType, typename T = char>
void play_game(){
    auto ui = make_shared<UIType>();
    auto board = make_shared<BoardType>();
    auto players = ui->setup_players();

    bgf::GameEngine<T> game(board, players, ui);
    game.run();
}



int main(){

    int choice;
    do{
        cout << "\n==========================\n"
             << "     Board Games Menu"
             << "\n==========================\n"
             << "01. SUS Tic-Tac-Toe\n"
             << "02. 4 In A Row Tic-Tac-Toe\n"
             << "03. 5x5 Tic-Tac-Toe\n"
             << "04. Word Tic-Tac-Toe\n"
             << "05. Misere Tic-Tac-Toe\n"
             << "06. Diamond Tic-Tac-Toe\n"
             << "07. 4x4 Tic-Tac-Toe\n"
             << "08. Pyramid Tic-Tac-Toe\n"
             << "09. Infinity Tic-Tac-Toe\n"
             << "10. Memory Tic-Tac-Toe\n"
             << "11. Numerical Tic-Tac-Toe\n"
             << "00. Exit\n"
             << "\nChoose a game: ";
        
        if(!(cin>>choice)){
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = -1;
            continue;
        }

        switch(choice){
        case 1:
            play_game<SUSBoard, SUSConsoleUI>();
            break; 
        case 2:
            play_game<FourInARowBoard, FourInARowConsoleUI>();
            break;
        case 3:
            play_game<FiveByFiveXOBoard, FiveByFiveXOConsoleUI>();
            break;
        case 4:
            play_game<WordXOBoard, WordXOConsoleUI>();
            break;
        case 5:
            play_game<MisereXOBoard, MisereXOConsoleUI>();
            break;
        case 6:
            play_game<DiamondXOBoard, DiamondXOConsoleUI>();
            break;
        case 7:
            play_game<TicTacToeBoard, TicTacToeConsoleUI>();
            break;
        case 8:
            play_game<PyramidBoard, PyramidConsoleUI>();
            break;  
        case 9:
            play_game<InfinityXOBoard, InfinityXOConsoleUI>();
            break;
        case 10:
            play_game<MemoryXOBoard, MemoryXOConsoleUI>();
            break;
        case 11:
            play_game<NumericalXOBoard, NumericalXOConsoleUI, int>();
            break;
        case 0:
           cout << "\nGoodbye!";
            break;
        default:
            cout << "Invalid choice! Please try again.\n";
            break;      
        }
    }
    while(choice!=0);

    return 0;
}

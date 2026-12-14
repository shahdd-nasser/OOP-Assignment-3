#include "BoardGame_Framework.h"
#include "SUS_Game.h"
#include "FourInARow_Game.h"

#include <iostream>
#include <limits>
#include <memory>

using namespace std;

void play_SUS() {
    auto ui = make_shared<SUSConsoleUI>();
    auto board = make_shared<SUSBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_FourInARow() {
    auto ui = make_shared<FourInARowConsoleUI>();
    auto board = make_shared<FourInARowBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    int choice = -1;

    do {
        cout << "\n============================\n"
             << "       Board Games Menu       \n"
             << "============================\n"
             << "1. SUS\n"
             << "2. Four-in-a-row\n"
             << "0. Exit\n"
             << "Choose a game: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a number.\n";
            continue;
        }

        switch (choice) {
        case 1:
            play_SUS();
            break;
        case 2:
            play_FourInARow();
            break;
        case 0:
            cout << "Goodbye!\n";
            break;
        default:
            cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 0);

    return 0;
}

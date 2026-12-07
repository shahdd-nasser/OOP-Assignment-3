#include <iostream>
#include <cstdlib>
using namespace std;

void displayXO(char board[3][3]) {
    cout << "Current Board State:" << endl;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            cout << board[i][j];
            if (j < 2) cout << " | ";
        }
        cout << endl;
        if (i < 2) cout << "--+---+--" << endl;
    }
}
int main() {
    char board[3][3] = {
        {'X', 'O', 'X'},
        {' ', 'X', 'O'},
        {'O', ' ', ' '}
    };

    displayXO(board);
    return 0;
}

void hideboard()
{
    system("cls"); // Use "cls" for Windows
} 

#include <iostream>

using namespace std;

char board[3][3] = {{'1', '2', '3'}, {'4', '5', '6'}, {'7', '8', '9'}};

void printBoard()
{
    cout << "\n";
    for (int row = 0; row < 3; row++)
    {
        cout << " " << board[row][0] << " | " << board[row][1] << " | " << board[row][2] << " \n";
        if (row < 2)
        {
            cout << "---+---+---\n";
        }
    }
    cout << "\n";
}

int main()
{
    printBoard();
    return 0;
}

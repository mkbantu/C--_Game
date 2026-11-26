#include <iostream>
#include <limits>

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

int getSlot(char mark)
{
    int slot = 0;

    while (true)
    {
        cout << "Player " << mark << ", choose a slot (1-9): ";

        if (!(cin >> slot))
        {
            if (cin.eof())
            {
                return -1;
            }

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a number.\n";
            continue;
        }

        if (slot < 1 || slot > 9)
        {
            cout << "Choose a number from 1 to 9.\n";
            continue;
        }

        int row = (slot - 1) / 3;
        int column = (slot - 1) % 3;

        if (board[row][column] == 'X' || board[row][column] == 'O')
        {
            cout << "That slot is already taken.\n";
            continue;
        }

        return slot;
    }
}

void placeMark(int slot, char mark)
{
    int row = (slot - 1) / 3;
    int column = (slot - 1) % 3;
    board[row][column] = mark;
}

bool hasWon(char mark)
{
    for (int i = 0; i < 3; i++)
    {
        if (board[i][0] == mark && board[i][1] == mark && board[i][2] == mark)
        {
            return true;
        }

        if (board[0][i] == mark && board[1][i] == mark && board[2][i] == mark)
        {
            return true;
        }
    }

    if (board[0][0] == mark && board[1][1] == mark && board[2][2] == mark)
    {
        return true;
    }

    if (board[0][2] == mark && board[1][1] == mark && board[2][0] == mark)
    {
        return true;
    }

    return false;
}

bool isFull()
{
    for (int row = 0; row < 3; row++)
    {
        for (int column = 0; column < 3; column++)
        {
            if (board[row][column] != 'X' && board[row][column] != 'O')
            {
                return false;
            }
        }
    }

    return true;
}

int main()
{
    char currentMark = 'X';

    printBoard();

    for (int turn = 0; turn < 9; turn++)
    {
        int slot = getSlot(currentMark);

        if (slot == -1)
        {
            return 0;
        }

        placeMark(slot, currentMark);
        printBoard();

        if (hasWon(currentMark))
        {
            cout << "Player " << currentMark << " wins!\n";
            return 0;
        }

        if (isFull())
        {
            cout << "It's a draw!\n";
            return 0;
        }

        currentMark = (currentMark == 'X') ? 'O' : 'X';
    }

    return 0;
}

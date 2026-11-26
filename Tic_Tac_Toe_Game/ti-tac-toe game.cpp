#include <iostream>
#include <limits>

using namespace std;

char board[3][3] = {{'1', '2', '3'}, {'4', '5', '6'}, {'7', '8', '9'}};

// Display the board and the lines that separate the cells.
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

// Put the numbers 1 to 9 back into the board before a new round.
void resetBoard()
{
    char slot = '1';
    for (int row = 0; row < 3; row++)
    {
        for (int column = 0; column < 3; column++)
        {
            board[row][column] = slot++;
        }
    }
}

// Keep asking until the player chooses a valid, empty slot.
// A return value of -1 means the player closed the input.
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

// Turn a slot number into row and column indexes, then store the mark.
void placeMark(int slot, char mark)
{
    int row = (slot - 1) / 3;
    int column = (slot - 1) % 3;
    board[row][column] = mark;
}

// Check every row, column, and diagonal for three matching marks.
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

// The board is full when no cell still holds a number.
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

// Ask the players if they want to play another game.
bool wantsReplay()
{
    char answer = 'n';
    cout << "Play again? (y/n): ";
    cin >> answer;
    return answer == 'y' || answer == 'Y';
}

int main()
{
    while (true)
    {
        resetBoard();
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
                break;
            }

            if (isFull())
            {
                cout << "It's a draw!\n";
                break;
            }

            currentMark = (currentMark == 'X') ? 'O' : 'X';
        }

        if (!wantsReplay())
        {
            break;
        }
    }

    return 0;
}

#include <iostream>

using namespace std;

void display(int wrongGuesses)
{
    cout << "\n  +---+\n"
            "  |   |\n";

    if (wrongGuesses >= 1)
    {
        cout << "  O   |\n";
    }
    else
    {
        cout << "      |\n";
    }

    if (wrongGuesses >= 4)
    {
        cout << " /|\\  |\n";
    }
    else if (wrongGuesses >= 3)
    {
        cout << " /|   |\n";
    }
    else if (wrongGuesses >= 2)
    {
        cout << "  |   |\n";
    }
    else
    {
        cout << "      |\n";
    }

    if (wrongGuesses >= 6)
    {
        cout << " / \\  |\n";
    }
    else if (wrongGuesses >= 5)
    {
        cout << " /    |\n";
    }
    else
    {
        cout << "      |\n";
    }

    cout << "      |\n"
            "=========\n";
}

int main()
{
    display(0);
    return 0;
}

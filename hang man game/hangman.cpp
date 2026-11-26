#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>
#include <vector>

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

string hideWord(const string &word)
{
    string hidden;

    for (size_t i = 0; i < word.length(); i++)
    {
        hidden += '_';
    }

    return hidden;
}

int main()
{
    vector<string> words = {"cat", "dog", "hat", "sun", "game", "code"};
    srand(static_cast<unsigned int>(time(nullptr)));

    string word = words[rand() % words.size()];
    string hidden = hideWord(word);

    display(0);
    cout << "Welcome to Hangman!\n";
    cout << "Word: " << hidden << "\n";

    return 0;
}

#include <cctype>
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

bool isInWord(const string &word, char guess)
{
    for (char letter : word)
    {
        if (letter == guess)
        {
            return true;
        }
    }

    return false;
}

void revealLetters(string &hidden, const string &word, char guess)
{
    for (size_t i = 0; i < word.length(); i++)
    {
        if (word[i] == guess)
        {
            hidden[i] = guess;
        }
    }
}

int main()
{
    vector<string> words = {"cat", "dog", "hat", "sun", "game", "code"};
    srand(static_cast<unsigned int>(time(nullptr)));

    string word = words[rand() % words.size()];
    string hidden = hideWord(word);
    string guessed;
    int wrongGuesses = 0;

    cout << "Welcome to Hangman!\n";

    while (wrongGuesses < 6 && hidden != word)
    {
        display(wrongGuesses);
        cout << "Word: " << hidden << "\n";
        cout << "Wrong guesses: " << wrongGuesses << " of 6\n";
        cout << "Enter a letter: ";

        char guess;

        if (!(cin >> guess))
        {
            return 0;
        }

        guess = static_cast<char>(tolower(static_cast<unsigned char>(guess)));

        if (!isalpha(static_cast<unsigned char>(guess)))
        {
            cout << "Please enter a letter.\n";
            continue;
        }

        if (guessed.find(guess) != string::npos)
        {
            cout << "You already tried that letter.\n";
            continue;
        }

        guessed += guess;

        if (isInWord(word, guess))
        {
            revealLetters(hidden, word, guess);
            cout << "Correct!\n";
        }
        else
        {
            wrongGuesses++;
            cout << "Wrong guess!\n";
        }
    }

    display(wrongGuesses);

    if (hidden == word)
    {
        cout << "You won! The word was " << word << "\n";
    }
    else
    {
        cout << "You lost! The word was " << word << "\n";
    }

    return 0;
}

#include <cctype>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

const int maxWrongGuesses = 6;

// Draw the gallows and add one body part for each wrong guess.
void display(int wrongGuesses)
{
    cout << "\n  +---+\n"
            "  |   |\n";

    //drawing the head of the man
    if (wrongGuesses >= 1)
    {
        cout << "  O   |\n";
    }
    else
    {
        cout << "      |\n";
    }

    //drawing the sticks for central part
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

    //drawing the bottom part of the man i mean the legs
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

//function to replace every letter of the secret word with an underscore.
string hideWord(const string &word)
{
    string hidden;

    for (size_t i = 0; i < word.length(); i++)
    {
        hidden += '_';
    }

    return hidden;
}

//function with no return type to print the hidden word with a space after each character.
void printWord(const string &word)
{
    for (char letter : word)
    {
        cout << letter << ' ';
    }

    cout << "\n";
}

//function to return true when the guessed letter appears somewhere in the word.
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

//function to fill in every position where the guessed letter belongs.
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

//this is thw main partt of the program and it is where the logic of the game is, we called all functions in this part to help us running the logic
int main()
{
    //we started by using default words as follows but later on we want to make it dynamic so that the user before starting guessing someone must firstly insert the word he or she want to guess
    vector<string> words = {"cat", "dog", "hat", "sun", "game", "code", "teacher"};
    srand(static_cast<unsigned int>(time(nullptr)));

    string word = words[rand() % words.size()];
    string hidden = hideWord(word);
    string guessed;
    string wrongLetters;
    int wrongGuesses = 0;

    cout << "Welcome to Hangman!\n";

    while (wrongGuesses < maxWrongGuesses && hidden != word)
    {
        display(wrongGuesses);
        cout << "Word: ";
        printWord(hidden);

        cout << "Incorrect Guesses: ";
        if (wrongLetters.empty())
        {
            cout << "none";
        }
        else
        {
            cout << wrongLetters;
        }
        cout << "\n";

        cout << "Guesses Left: " << maxWrongGuesses - wrongGuesses << "\n";
        cout << "Guess a letter: ";

        char guess;

        if (!(cin >> guess))
        {
            return 0;
        }

        guess = static_cast<char>(tolower(static_cast<unsigned char>(guess)));

        if (!isalpha(static_cast<unsigned char>(guess)))
        {
            cout << "Please enter a single letter.\n";
            continue;
        }

        if (guessed.find(guess) != string::npos)
        {
            cout << "You already guessed that letter.\n";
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

            if (!wrongLetters.empty())
            {
                wrongLetters += ", ";
            }

            wrongLetters += guess;
            cout << "Wrong guess!\n";
        }
    }

    display(wrongGuesses);
//done
    if (hidden == word)
    {
        cout << "Congratulations! You guessed the word \"" << word << "\" correctly!\n";
    }
    else
    {
        cout << "You lost! The correct word was \"" << word << "\".\n";
    }

    return 0;
}

#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include <fstream>
#include <cstring>
#include <chrono>
#include <algorithm>
#include <conio.h>
#include <windows.h>

using namespace std;
using namespace std::chrono;

// ---------------- SETTINGS ----------------

struct Difficulty
{
    string name;
    int maxMistakes;
    int timeLimit;
};

const int pointsCorrect = 10;
const int pointsWrong = -5;
const int pointsHint = -10;
const int pointsWin = 50;
const int perfectBonus = 25;

const string HISTORY_FILE = "hangman_history.txt";

// ---------------- INPUT HELPERS ----------------

int readInt(const string &prompt, int minimum, int maximum)
{
    int value;

    while (true)
    {
        cout << prompt;

        if (cin >> value && value >= minimum && value <= maximum)
            return value;

        cout << "Invalid choice. Please enter a number from "
             << minimum << " to " << maximum << ".\n";

        cin.clear();
        cin.ignore(10000, '\n');
    }
}

string readName(const string &prompt)
{
    string name;

    while (true)
    {
        cout << prompt;
        cin >> name;

        if (!name.empty())
            return name;

        cout << "Name cannot be empty.\n";
    }
}

// ---------------- HANGMAN DRAWING ----------------

void display(int wrongGuesses)
{
    cout << "  +---+\n";
    cout << "  |   |\n";

    if (wrongGuesses >= 1)
        cout << "  O   |\n";
    else
        cout << "      |\n";

    if (wrongGuesses >= 4)
        cout << " /|\\  |\n";
    else if (wrongGuesses >= 3)
        cout << " /|   |\n";
    else if (wrongGuesses >= 2)
        cout << "  |   |\n";
    else
        cout << "      |\n";

    if (wrongGuesses >= 6)
        cout << " / \\  |\n";
    else if (wrongGuesses >= 5)
        cout << " /    |\n";
    else
        cout << "      |\n";

    cout << "      |\n";
    cout << "____________\n";
}

// Convert the selected difficulty's mistakes into six drawing stages.
int drawingStage(int wrongGuesses, int maxMistakes)
{
    if (wrongGuesses <= 0)
        return 0;

    if (wrongGuesses >= maxMistakes)
        return 6;

    return (wrongGuesses * 6 + maxMistakes / 2) / maxMistakes;
}

// ---------------- WORD FUNCTIONS ----------------

string hideWord(const string &word)
{
    string hidden;

    for (char letter : word)
        hidden += (letter == ' ') ? ' ' : '_';

    return hidden;
}

void printWord(const string &word)
{
    for (char letter : word)
        cout << letter << ' ';

    cout << "\n";
}

bool isInWord(const string &word, char guess)
{
    return word.find(guess) != string::npos;
}

void revealLetters(string &hidden, const string &word, char guess)
{
    for (size_t i = 0; i < word.length(); i++)
    {
        if (word[i] == guess)
            hidden[i] = guess;
    }
}

// ---------------- DIFFICULTY AND CATEGORY ----------------

Difficulty chooseDifficulty()
{
    cout << "\n\t\t SELECT LEVEL \n";
    cout << "___________________________________\n";
    cout << "1. Easy   (8 mistakes, 120 seconds)\n";
    cout << "2. Medium (6 mistakes, 90 seconds)\n";
    cout << "3. Hard   (4 mistakes, 60 seconds)\n";

    int choice = readInt("Choose difficulty: ", 1, 3);

    if (choice == 1)
        return {"Easy", 8, 120};
    else if (choice == 2)
        return {"Medium", 6, 90};

    return {"Hard", 4, 60};
}

vector<string> chooseCategory()
{
    vector<string> animals = {
        "elephant", "tiger", "rabbit", "giraffe", "monkey"
    };

    vector<string> movies = {
        "avatar", "titanic", "frozen", "inception", "gladiator"
    };

    vector<string> countries = {
        "rwanda", "kenya", "uganda", "canada", "brazil"
    };

    vector<string> programming = {
        "computer", "variable", "function", "compiler", "algorithm"
    };

    cout << "\n\t\t SELECT CATEGORY \n";
    cout<<"__________________________________\n";
    cout << "1. Animals\n";
    cout << "2. Movies\n";
    cout << "3. Countries\n";
    cout << "4. Programming Terms\n";

    int choice = readInt("Choose category: ", 1, 4);

    switch (choice)
    {
        case 1:
            cout << "Category: Animals\n";
            return animals;
        case 2:
            cout << "Category: Movies\n";
            return movies;
        case 3:
            cout << "Category: Countries\n";
            return countries;
        default:
            cout << "Category: Programming Terms\n";
            return programming;
    }
}

// ---------------- PLAYER VS PLAYER SECRET WORD ----------------

string enterSecretWord()
{
    string word;
    char ch;

    cout << "\nPlayer 1: Enter the secret word (letters only): ";

    while (true)
    {
        ch = _getch();

        if (ch == '\r')
        {
            if (!word.empty())
                break;

            cout << "\nPlease enter at least one letter: ";
        }
        else if (ch == '\b')
        {
            if (!word.empty())
            {
                word.pop_back();
                cout << "\b \b";
            }
        }
        else if (isalpha(static_cast<unsigned char>(ch)))
        {
            word += static_cast<char>(
                tolower(static_cast<unsigned char>(ch)));
            cout << '*';
        }
    }

    cout << "\nSecret word saved.\n";
    return word;
}

// ---------------- HINT SYSTEM ----------------

// One hint use reveals one randomly selected unrevealed letter.
// If that letter occurs more than once, all its positions are revealed.
bool useHint(string &hidden, const string &word,
             string &guessed, int &hintsRemaining, int &score)
{
    if (hintsRemaining <= 0)
    {
        cout << "\nNo hints remaining. You selected no hints or used them all.\n";
        return false;
    }

    vector<char> availableLetters;

    for (size_t i = 0; i < word.length(); i++)
    {
        if (word[i] != ' ' && hidden[i] == '_' &&
            find(availableLetters.begin(), availableLetters.end(), word[i])
                == availableLetters.end())
        {
            availableLetters.push_back(word[i]);
        }
    }

    if (availableLetters.empty())
    {
        cout << "\nThere are no hidden letters left to reveal.\n";
        return false;
    }

    char hintLetter = availableLetters[rand() % availableLetters.size()];

    revealLetters(hidden, word, hintLetter);

    if (guessed.find(hintLetter) == string::npos)
        guessed += hintLetter;

    hintsRemaining--;
    score += pointsHint;

    cout << "\n\t\t HINT USED\n";
    cout << "_________________________________\n";
    cout << "One letter revealed: " << hintLetter << "\n";
    cout << "Updated word: ";
    printWord(hidden);
    cout << "Hints remaining: " << hintsRemaining << "\n";
    cout << "Hint penalty: " << pointsHint << " points\n";
    cout << "Current score: " << score << "\n";
    cout << "________________________________\n";

    return true;
}

// ---------------- TIMER / KEYBOARD INPUT ----------------

// The timer begins on the first key pressed by the guesser.
// The first key can be a letter or '?' to request a hint.
char getTimedGuess(int timeLimit, bool &timerStarted,
                   steady_clock::time_point &deadline)
{
    int previousSecond = -1;

    while (true)
    {
        if (timerStarted)
        {
            int remaining = static_cast<int>(
                duration_cast<seconds>(
                    deadline - steady_clock::now()).count());

            if (steady_clock::now() >= deadline)
                return '\0';

            if (remaining != previousSecond)
            {
                cout << "\rTime remaining: " << remaining
                     << " seconds | Enter a letter (or ? for hint): "
                     << flush;
                previousSecond = remaining;
            }
        }
        else
        {
            cout << "\rWaiting for your first keypress "
                 << "(a letter or ? for a hint)... " << flush;
        }

        if (_kbhit())
        {
            char key = _getch();

            // Ignore special keys such as arrow keys.
            if (key == 0 || key == 224)
            {
                _getch();
                continue;
            }

            if (key == '\r' || key == '\n')
                continue;

            if (!timerStarted)
            {
                timerStarted = true;
                deadline = steady_clock::now() + seconds(timeLimit);
            }

            cout << key << "\n";
            return key;
        }

        Sleep(30);
    }
}

char getUntimedGuess()
{
    char guess;

    cout << "Enter a letter (or ? for a hint): ";
    cin >> guess;

    return guess;
}

// ---------------- SCORE HISTORY ----------------

void saveHistory(const string &player, const string &mode,
                 int score, const string &result)
{
    ofstream file(HISTORY_FILE.c_str(), ios::app);

    if (!file)
    {
        cout << "Warning: Could not save score history.\n";
        return;
    }

    time_t now = time(nullptr);
    tm *localTime = localtime(&now);

    char dateText[30];
    if (localTime != nullptr)
        strftime(dateText, sizeof(dateText), "%Y-%m-%d %H:%M", localTime);
    else
        strcpy(dateText, "Unknown date");

    file << dateText << " | "
         << mode << " | "
         << player << " | "
         << score << " points | "
         << result << "\n";

    file.close();
}

void displayHistory()
{
    ifstream file(HISTORY_FILE.c_str());
    string line;

    cout << "\n\t\t SCORE HISTORY \n";

    if (!file)
    {
        cout << "No score history yet. Play a game first.\n";
        cout << "History file: " << HISTORY_FILE << "\n";
        cout << "_________________________________________\n";
        return;
    }

    bool hasRecords = false;

    while (getline(file, line))
    {
        cout << line << "\n";
        hasRecords = true;
    }

    if (!hasRecords)
        cout << "No games recorded yet.\n";

    cout << "___________________________________________\n";
    file.close();
}

// ---------------- PLAY ONE GAME ----------------

void playGame()
{
    cout << "\n\t\t HANGMAN GAME MODES \n";
    cout << "1. Single Player (computer selects a word)\n";
    cout << "2. Player vs Player (Player 1 enters a word)\n";

    int mode = readInt("Choose mode: ", 1, 2);

    string playerName;
    string word;
    string modeName;

    if (mode == 1)
    {
        playerName = readName("Enter player name: ");
        modeName = "Single Player";

        vector<string> words = chooseCategory();
        word = words[rand() % words.size()];
    }
    else
    {
        modeName = "Player vs Player";

        string player1 = readName("Player 1 name: ");
        playerName = readName("Player 2 name: ");

        system("cls");
        cout << player1 << ", enter a secret word for "
             << playerName << " to guess.\n";

        word = enterSecretWord();

        system("cls");
        cout << "Player 2 (" << playerName
             << "), it is your turn to guess!\n";
        cout << "Player 1's secret word is hidden.\n";
    }

    Difficulty level = chooseDifficulty();

    // Ask how many optional hints the guesser wants.
    cout << "\n\t\t OPTIONAL HINTS \n";
    cout<<"____________________________________\n";
    cout << "0. No hints\n";
    cout << "1. One hint (one letter can be revealed)\n";
    cout << "2. Two hints (two letters can be revealed)\n";
    cout << "Each hint reveals one different hidden letter.\n";
    cout << "Each hint costs 10 points.\n";

    int hintsRemaining = readInt("Choose hints (0, 1 or 2): ", 0, 2);

    if (hintsRemaining == 0)
        cout << "Hints disabled for this game.\n";
    else
        cout << hintsRemaining << " hint(s) selected.\n";

    cout << "\n\t\t TIMER MODE\n";
    cout<<"_____________________________\n";
    cout << "1. Enable timer\n";
    cout << "2. Disable timer\n";

    int timerChoice = readInt("Choose timer mode: ", 1, 2);
    bool timerMode = (timerChoice == 1);

    string hidden = hideWord(word);
    string guessed;
    string wrongLetters;

    int wrongGuesses = 0;
    int score = 0;
    bool timeExpired = false;
    bool timerStarted = false;
    steady_clock::time_point deadline;

    cout << "\nGame is ready!\n";
    cout << "Difficulty: " << level.name << "\n";
    cout << "Maximum mistakes: " << level.maxMistakes << "\n";

    if (timerMode)
        cout << "Time limit: " << level.timeLimit
             << " seconds. The timer starts with your first keypress.\n";
    else
        cout << "Timer: Disabled\n";

    cout << "\nPress any key to begin...";
    _getch();

    // ---------------- MAIN GAME LOOP ----------------

    while (wrongGuesses < level.maxMistakes && hidden != word)
    {
        system("cls");

        // Check whether the timer has expired.
        if (timerMode && timerStarted &&
            steady_clock::now() >= deadline)
        {
            timeExpired = true;
            break;
        }

        int stage = drawingStage(wrongGuesses, level.maxMistakes);
        display(stage);

        cout << "\nWord: ";
        printWord(hidden);

        cout << "Incorrect guesses: ";
        if (wrongLetters.empty())
            cout << "None";
        else
            cout << wrongLetters;
        cout << "\n";

        cout << "Mistakes remaining: "
             << level.maxMistakes - wrongGuesses << "\n";

        cout << "Hints remaining: " << hintsRemaining << "\n";
        cout << "Current score: " << score << "\n";

        char guess;

        if (timerMode)
        {
            guess = getTimedGuess(level.timeLimit,
                                  timerStarted, deadline);

            if (guess == '\0')
            {
                timeExpired = true;
                break;
            }
        }
        else
        {
            guess = getUntimedGuess();
        }

        guess = static_cast<char>(
            tolower(static_cast<unsigned char>(guess)));

        // Hint request
        if (guess == '?')
        {
            bool used = useHint(hidden, word, guessed,
                                hintsRemaining, score);

            if (used)
            {
                cout << "\nPress any key to continue...";
                _getch();
            }
            else
            {
                cout << "\nPress any key to continue...";
                _getch();
            }

            continue;
        }

        // Validate letter
        if (!isalpha(static_cast<unsigned char>(guess)))
        {
            cout << "Please enter one letter or ? for a hint.\n";
            Sleep(1000);
            continue;
        }

        // Prevent repeated guesses
        if (guessed.find(guess) != string::npos)
        {
            cout << "You already guessed that letter!\n";
            Sleep(1000);
            continue;
        }

        guessed += guess;

        if (isInWord(word, guess))
        {
            revealLetters(hidden, word, guess);
            score += pointsCorrect;
            cout << "Correct guess! +10 points\n";
        }
        else
        {
            wrongGuesses++;

            if (!wrongLetters.empty())
                wrongLetters += ", ";

            wrongLetters += guess;
            score += pointsWrong;

            cout << "Wrong guess! -5 points\n";
        }

        Sleep(700);
    }

    // ---------------- FINAL RESULT ----------------

    system("cls");

    if (timeExpired)
    {
        display(6);
    }
    else
    {
        display(drawingStage(wrongGuesses, level.maxMistakes));
    }

    cout << "\n\t\t GAME RESULT \n";
    cout<<"___________________________________\n";

    string result;

    if (hidden == word)
    {
        result = "WIN";
        cout << "CONGRATULATIONS! YOU WON!\n";

        score += pointsWin;
        cout << "Winning bonus: +50 points\n";

        if (wrongGuesses == 0)
        {
            score += perfectBonus;
            cout << "Perfect game bonus: +25 points\n";
        }
    }
    else if (timeExpired)
    {
        result = "TIME UP";
        cout << "TIME IS UP! YOU LOST!\n";
    }
    else
    {
        result = "LOSS";
        cout << "GAME OVER! YOU LOST!\n";
    }

    cout << "Correct word: " << word << "\n";
    cout << "Total mistakes: " << wrongGuesses << "\n";
    cout << "Final score: " << score << " points\n";
    cout << "_________________________________________\n";

    saveHistory(playerName, modeName, score, result);

    cout << "\nScore saved to " << HISTORY_FILE << ".\n";
    cout << "Press any key to return to the main menu...";
    _getch();
}

// ---------------- MAIN MENU ----------------

int main()
{
    srand(static_cast<unsigned int>(time(nullptr)));

    while (true)
    {
        system("cls");

        cout << "\n             WELCOME TO HANGMAN\n";
        cout << "________________________________________\n";
        cout << "1. Play Game\n";
        cout << "2. View Score History\n";
        cout << "3. Exit\n";
        cout << "_________________________________________\n";

        int choice = readInt("Choose an option: ", 1, 3);

        if (choice == 1)
        {
            playGame();
        }
        else if (choice == 2)
        {
            system("cls");
            displayHistory();

            cout << "\nPress any key to return to the main menu...";
            _getch();
        }
        else
        {
            cout << "\nThank you for playing Hangman!\n";
            break;
        }
    }

    return 0;
}

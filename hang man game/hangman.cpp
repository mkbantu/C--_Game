// Enhanced Hangman Game - C++17 (Windows / Visual Studio)
// Keeps the original single-player, player-vs-player, timer, hints,
// score history and difficulty features, and adds profiles, achievements,
// leaderboard, combos, daily challenge, power-ups and tournaments.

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
#include <map>
#include <set>
#include <sstream>
#include <iomanip>
#include <conio.h>
#include <windows.h>
#include <thread>
#include <atomic>
#include <mutex>

using namespace std;
using namespace std::chrono;

const string HISTORY_FILE = "hangman_history.txt";
const string PROFILE_FILE = "hangman_profiles.txt";
const int POINTS_CORRECT = 10;
const int POINTS_WRONG = -5;
const int POINTS_HINT = -10;
const int POINTS_WIN = 50;
const int PERFECT_BONUS = 25;

struct Difficulty {
    string name;
    int maxMistakes;
    int timeLimit;
};

struct Profile {
    int games = 0;
    int wins = 0;
    int losses = 0;
    int bestScore = 0;
    int currentWinStreak = 0;
    int bestWinStreak = 0;
    set<string> achievements;
};

struct GameResult {
    int score = 0;
    bool won = false;
    bool timedOut = false;
    int wrongGuesses = 0;
};

map<string, Profile> profiles;

// ---------------- CONSOLE DISPLAY ----------------
void setTextColor(WORD color);

// ---------------- BASIC HELPERS ----------------

void pauseScreen(const string& message = "Press any key to continue...") {
    cout << "\n" << message;
    _getch();
}

int readInt(const string& prompt, int minimum, int maximum) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minimum && value <= maximum) return value;
        cout << "Invalid choice. Enter a number from " << minimum << " to " << maximum << ".\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

string readName(const string& prompt) {
    string name;
    while (true) {
        cout << prompt;
        cin >> name;
        if (!name.empty()) return name;
        cout << "Name cannot be empty.\n";
    }
}

// Enter 0 at player-name setup screens to return to the previous menu.
string readNameOrBack(const string& prompt) {
    string name;
    while (true) {
        cout << prompt;
        cin >> name;
        if (name == "0") return "";
        if (!name.empty()) return name;
        cout << "Name cannot be empty.\n";
    }
}

void clearScreen() {
    system("cls");
    setTextColor(7);
}

// Enter 0 at selection screens to return to the previous screen.
int readIntOrBack(const string& prompt, int minimum, int maximum) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= 0 && value <= maximum && (value == 0 || value >= minimum))
            return value;
        cout << "Invalid choice. Enter 0 to go back or a number from "
             << minimum << " to " << maximum << ".\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}
void waitMs(int ms) { Sleep(ms); }

void soundEffect(const string& type) {
    // Uses built-in Windows tones; no external audio files are required.
    if (type == "correct") Beep(900, 100);
    else if (type == "wrong") Beep(250, 180);
    else if (type == "win") { Beep(700, 120); Beep(950, 160); Beep(1200, 220); }
    else if (type == "lose") { Beep(400, 180); Beep(250, 300); }
    else if (type == "warning") Beep(1100, 80);
}

void victoryAnimation() {
    cout << "\n";
    const string frames[] = {"  YOU DID IT!", "  YOU DID IT!!", "  YOU DID IT!!!"};
    for (int i = 0; i < 3; ++i) {
        cout << "\r" << frames[i] << flush;
        soundEffect("correct");
        waitMs(180);
    }
    cout << "\n";
    soundEffect("win");
}

string currentDate() {
    time_t now = time(nullptr);
    tm* timeInfo = localtime(&now);
    if (timeInfo == nullptr) return "0000-00-00";
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d", timeInfo);
    return buffer;
}

// ---------------- PROFILE STORAGE ----------------

void loadProfiles() {
    ifstream file(PROFILE_FILE);
    if (!file) return;
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string name, achievements;
        Profile p;
        string field;
        if (!getline(ss, name, '|')) continue;
        if (!getline(ss, field, '|')) continue;
        p.games = stoi(field);
        if (!getline(ss, field, '|')) continue;
        p.wins = stoi(field);
        if (!getline(ss, field, '|')) continue;
        p.losses = stoi(field);
        if (!getline(ss, field, '|')) continue;
        p.bestScore = stoi(field);
        if (!getline(ss, field, '|')) continue;
        p.currentWinStreak = stoi(field);
        if (!getline(ss, field, '|')) continue;
        p.bestWinStreak = stoi(field);
        getline(ss, achievements);
        string item;
        stringstream as(achievements);
        while (getline(as, item, ',')) if (!item.empty()) p.achievements.insert(item);
        profiles[name] = p;
    }
}

void saveProfiles() {
    ofstream file(PROFILE_FILE);
    for (const auto& entry : profiles) {
        const string& name = entry.first;
        const Profile& p = entry.second;
        file << name << '|' << p.games << '|' << p.wins << '|' << p.losses << '|'
             << p.bestScore << '|' << p.currentWinStreak << '|' << p.bestWinStreak << '|';
        bool first = true;
        for (const string& a : p.achievements) {
            if (!first) file << ',';
            file << a;
            first = false;
        }
        file << '\n';
    }
}

Profile& getProfile(const string& player) { return profiles[player]; }

void unlockAchievement(const string& player, const string& achievement) {
    Profile& p = getProfile(player);
    if (p.achievements.insert(achievement).second) {
        cout << "\n*** ACHIEVEMENT UNLOCKED: " << achievement << "! ***\n";
        soundEffect("win");
    }
}

void updateProfile(const string& player, const GameResult& result) {
    Profile& p = getProfile(player);
    p.games++;
    if (result.won) {
        p.wins++;
        p.currentWinStreak++;
        p.bestWinStreak = max(p.bestWinStreak, p.currentWinStreak);
    } else {
        p.losses++;
        p.currentWinStreak = 0;
    }
    p.bestScore = max(p.bestScore, result.score);

    if (result.won && p.wins == 1) unlockAchievement(player, "First Victory");
    if (result.won && result.wrongGuesses == 0) unlockAchievement(player, "Perfect Game");
    if (result.won && result.score >= 100) unlockAchievement(player, "Century Scorer");
    if (p.currentWinStreak >= 3) unlockAchievement(player, "Three-Win Streak");
    if (p.currentWinStreak >= 5) unlockAchievement(player, "Five-Win Streak");
    if (p.games >= 10) unlockAchievement(player, "Dedicated Player");
    saveProfiles();
}

void displayProfiles() {
    clearScreen();
    cout << "\n============== PLAYER PROFILES ==============\n";
    if (profiles.empty()) cout << "No profiles yet. Play a game to create one.\n";
    for (const auto& entry : profiles) {
        const Profile& p = entry.second;
        double rate = p.games ? (100.0 * p.wins / p.games) : 0.0;
        cout << "\nPlayer: " << entry.first
             << "\nGames played: " << p.games
             << "\nWins: " << p.wins
             << "\nLosses: " << p.losses
             << "\nWin rate: " << fixed << setprecision(1) << rate << "%"
             << "\nBest score: " << p.bestScore
             << "\nWin streak: " << p.currentWinStreak
             << "\nBest streak: " << p.bestWinStreak
             << "\nAchievements: " << p.achievements.size() << "\n";
    }
    pauseScreen("Press any key to return to the main menu...");
}

void displayAchievements() {
    clearScreen();
    cout << "\n============== ACHIEVEMENT GUIDE ==============\n";
    cout << "First Victory       - Win your first game\n"
         << "Perfect Game        - Win without a wrong guess\n"
         << "Century Scorer      - Finish a game with 100+ points\n"
         << "Three-Win Streak    - Win three games in a row\n"
         << "Five-Win Streak     - Win five games in a row\n"
         << "Tournament Champion - Win a multiplayer tournament\n"
         << "Dedicated Player    - Play ten games\n\n";
    for (const auto& entry : profiles) {
        cout << entry.first << ": ";
        if (entry.second.achievements.empty()) cout << "No achievements yet";
        else for (const string& a : entry.second.achievements) cout << "[" << a << "] ";
        cout << "\n";
    }
    pauseScreen("Press any key to return to the main menu...");
}

void displayLeaderboard() {
    clearScreen();
    vector<pair<string, Profile>> ranking(profiles.begin(), profiles.end());
    sort(ranking.begin(), ranking.end(), [](const pair<string, Profile>& a, const pair<string, Profile>& b) {
        if (a.second.bestScore != b.second.bestScore) return a.second.bestScore > b.second.bestScore;
        return a.second.wins > b.second.wins;
    });
    cout << "\n================ LEADERBOARD ================\n";
    cout << left << setw(8) << "Rank" << setw(20) << "Player" << setw(14) << "Best Score" << "Wins\n";
    cout << "----------------------------------------------\n";
    int rank = 1;
    for (const auto& entry : ranking) {
        cout << left << setw(8) << rank++ << setw(20) << entry.first
             << setw(14) << entry.second.bestScore << entry.second.wins << "\n";
    }
    if (ranking.empty()) cout << "No leaderboard entries yet.\n";
    pauseScreen("Press any key to return to the main menu...");
}

// ---------------- HANGMAN WORDS / CATEGORIES ----------------

vector<string> animals = {"elephant", "tiger", "rabbit", "giraffe", "monkey", "dolphin", "kangaroo"};
vector<string> movies = {"avatar", "titanic", "frozen", "inception", "gladiator", "matrix"};
vector<string> countries = {"rwanda", "kenya", "uganda", "canada", "brazil", "japan", "nigeria"};
vector<string> programming = {"computer", "variable", "function", "compiler", "algorithm", "database", "network"};

vector<string> chooseCategory(string& categoryName) {
    clearScreen();
    cout << "\nSELECT CATEGORY\n"
         << "1. Animals\n"
         << "2. Movies\n"
         << "3. Countries\n"
         << "4. Programming Terms\n"
         << "0. Back\n";
    int choice = readIntOrBack("Choose category: ", 1, 4);
    if (choice == 0) return {};
    clearScreen();
    if (choice == 1) { categoryName = "Animals"; return animals; }
    if (choice == 2) { categoryName = "Movies"; return movies; }
    if (choice == 3) { categoryName = "Countries"; return countries; }
    categoryName = "Programming Terms"; return programming;
}

Difficulty chooseDifficulty() {
    clearScreen();
    cout << "\nSELECT LEVEL\n"
         << "1. Easy   - 8 mistakes, 120 seconds\n"
         << "2. Medium - 6 mistakes, 90 seconds\n"
         << "3. Hard   - 4 mistakes, 60 seconds\n"
         << "0. Back\n";
    int choice = readIntOrBack("Choose difficulty: ", 1, 3);
    clearScreen();
    if (choice == 0) return {"BACK", 0, 0};
    if (choice == 1) return {"Easy", 8, 120};
    if (choice == 2) return {"Medium", 6, 90};
    return {"Hard", 4, 60};
}

string enterSecretWord() {
    string word;
    cout << "Enter the secret word (letters only; hidden while typing): ";
    while (true) {
        int ch = _getch();
        if (ch == '\r') {
            if (!word.empty()) break;
            cout << "\nPlease enter at least one letter: ";
        } else if (ch == '\b') {
            if (!word.empty()) { word.pop_back(); cout << "\b \b"; }
        } else if (isalpha(static_cast<unsigned char>(ch))) {
            word += static_cast<char>(tolower(static_cast<unsigned char>(ch)));
            cout << '*';
        }
    }
    cout << "\nSecret word saved.\n";
    return word;
}

string hideWord(const string& word) {
    string hidden;
    for (char c : word) hidden += (c == ' ') ? ' ' : '_';
    return hidden;
}

void printWord(const string& word) { for (char c : word) cout << c << ' '; cout << '\n'; }
bool isInWord(const string& word, char guess) { return word.find(guess) != string::npos; }
void revealLetters(string& hidden, const string& word, char guess) {
    for (size_t i = 0; i < word.size(); ++i) if (word[i] == guess) hidden[i] = guess;
}

int drawingStage(int wrong, int maxMistakes) {
    if (wrong <= 0) return 0;
    if (wrong >= maxMistakes) return 6;
    return (wrong * 6 + maxMistakes / 2) / maxMistakes;
}

void displayHangman(int wrong) {
    cout << "  +---+\n  |   |\n";
    cout << (wrong >= 1 ? "  O   |\n" : "      |\n");
    if (wrong >= 4) cout << " /|\\  |\n";
    else if (wrong >= 3) cout << " /|   |\n";
    else if (wrong >= 2) cout << "  |   |\n";
    else cout << "      |\n";
    if (wrong >= 6) cout << " / \\  |\n";
    else if (wrong >= 5) cout << " /    |\n";
    else cout << "      |\n";
    cout << "      |\n____________\n";
}

// Definitions and clues for the built-in vocabulary.
string getDefinition(const string& word) {
    static const map<string, string> clues = {
        {"elephant", "A very large animal with a long trunk."},
        {"tiger", "A large striped wild cat."},
        {"rabbit", "A small animal with long ears that hops."},
        {"giraffe", "A tall African animal with a very long neck."},
        {"monkey", "A primate that often climbs trees."},
        {"dolphin", "An intelligent sea mammal."},
        {"kangaroo", "An Australian animal that hops and carries its young in a pouch."},
        {"avatar", "A science-fiction film featuring the world of Pandora."},
        {"titanic", "A film about a famous ship and a love story."},
        {"frozen", "An animated film featuring Elsa and Anna."},
        {"inception", "A science-fiction film about dreams within dreams."},
        {"gladiator", "A historical action film set in ancient Rome."},
        {"matrix", "A science-fiction film about a simulated reality."},
        {"rwanda", "An East African country known as the Land of a Thousand Hills."},
        {"kenya", "An East African country whose capital is Nairobi."},
        {"uganda", "A country in East Africa; its capital is Kampala."},
        {"canada", "A large country in North America."},
        {"brazil", "The largest country in South America."},
        {"japan", "An island country in East Asia."},
        {"nigeria", "An African country with Abuja as its capital."},
        {"computer", "An electronic device that processes data."},
        {"variable", "A named storage location whose value can change."},
        {"function", "A reusable block of code that performs a task."},
        {"compiler", "A program that translates source code."},
        {"algorithm", "A step-by-step procedure for solving a problem."},
        {"database", "An organized collection of information."},
        {"network", "Connected devices that communicate and share resources."}
    };
    auto it = clues.find(word);
    if (it != clues.end()) return it->second;
    return "No definition is available. Think about the selected category.";
}

// ---------------- TIMER AND INPUT ----------------

char getTimedGuess(int timeLimit, bool& timerStarted, steady_clock::time_point& deadline) {
    int previousSecond = -1;
    while (true) {
        if (timerStarted) {
            int remaining = static_cast<int>(duration_cast<seconds>(deadline - steady_clock::now()).count());
            if (steady_clock::now() >= deadline) return '\0';
            if (remaining != previousSecond) {
                if (remaining <= 10 && remaining > 0) soundEffect("warning");
                cout << "\rTime remaining: " << remaining << "s | Letter, ? hint, ! power-up: " << flush;
                previousSecond = remaining;
            }
        } else {
            cout << "\rWaiting for your first keypress (letter, ? or !) ... " << flush;
        }
        if (_kbhit()) {
            int key = _getch();
            if (key == 0 || key == 224) { _getch(); continue; }
            if (key == '\r' || key == '\n') continue;
            if (!timerStarted) { timerStarted = true; deadline = steady_clock::now() + seconds(timeLimit); }
            cout << static_cast<char>(key) << "\n";
            return static_cast<char>(key);
        }
        Sleep(25);
    }
}

char getUntimedGuess() {
    cout << "Enter a letter (? for hint, ! for power-up): ";
    return static_cast<char>(_getch());
}

// ---------------- HINTS / POWER-UPS ----------------

bool useHint(string& hidden, const string& word, string& guessed, int& hintsRemaining, int& score) {
    cout << "\nHINT HELP\n"
         << "Each hint reveals ONE hidden character (letter).\n"
         << "If that letter appears more than once, every matching position is revealed.\n"
         << "You also receive a definition/clue for the secret word.\n"
         << "Cost: 10 points per hint.\n";
    if (hintsRemaining <= 0) { cout << "No hints remaining.\n"; return false; }
    vector<char> available;
    for (size_t i = 0; i < word.size(); ++i) {
        if (word[i] != ' ' && hidden[i] == '_' && find(available.begin(), available.end(), word[i]) == available.end())
            available.push_back(word[i]);
    }
    if (available.empty()) { cout << "There are no hidden letters left.\n"; return false; }
    char letter = available[rand() % available.size()];
    revealLetters(hidden, word, letter);
    if (guessed.find(letter) == string::npos) guessed += letter;
    --hintsRemaining;
    score += POINTS_HINT;
    clearScreen();
    cout << "\n============== INTELLIGENT HINT ==============\n"
         << "Characters revealed: ONE letter (all its matching positions)\n"
         << "Clue: " << getDefinition(word) << "\n"
         << "Revealed letter: " << letter << "\n"
         << "Hint penalty: -10 points\n"
         << "Hints remaining: " << hintsRemaining << "\n";
    return true;
}

void usePowerUp(int& extraLives, int& bonusTime, bool& doubleNext, bool& powerUpUsed,
                bool timerMode, bool& timerStarted, steady_clock::time_point& deadline) {
    if (powerUpUsed) { cout << "You have already used your power-up this game.\n"; return; }
    cout << "\nPOWER-UP MENU\n1. Extra life (+1 mistake allowed)\n2. Time boost (+15 seconds)\n3. Double points on next correct guess\n0. Back to game\n";
    int choice = readIntOrBack("Choose power-up: ", 1, 3);
    if (choice == 0) return;
    if (choice == 1) { ++extraLives; cout << "Extra life activated!\n"; }
    else if (choice == 2) {
        bonusTime += 15;
        if (timerMode && timerStarted) deadline += seconds(15);
        cout << "15 extra seconds added!\n";
    } else { doubleNext = true; cout << "Your next correct guess earns double points!\n"; }
    powerUpUsed = true;
}

// ---------------- HISTORY ----------------

void saveHistory(const string& player, const string& mode, int score, const string& result) {
    ofstream file(HISTORY_FILE, ios::app);
    if (!file) { cout << "Warning: Could not save score history.\n"; return; }
    time_t now = time(nullptr);
    tm* timeInfo = localtime(&now);
    char dateText[30];
    if (timeInfo != nullptr)
        strftime(dateText, sizeof(dateText), "%Y-%m-%d %H:%M", timeInfo);
    else
        strcpy(dateText, "Unknown date");
    file << dateText << " | " << mode << " | " << player << " | " << score << " points | " << result << '\n';
}

void displayHistory() {
    clearScreen();
    ifstream file(HISTORY_FILE);
    string line;
    cout << "\n============== SCORE HISTORY ==============\n";
    if (!file) cout << "No score history yet.\n";
    else { bool any = false; while (getline(file, line)) { cout << line << '\n'; any = true; } if (!any) cout << "No games recorded yet.\n"; }
    pauseScreen("Press any key to return to the main menu...");
}

// ---------------- CORE GAME ROUND ----------------

GameResult playRound(const string& player, const string& word, const string& modeName,
                     Difficulty level, bool timerMode, int startingHints = 1) {
    string hidden = hideWord(word), guessed, wrongLetters;
    int wrong = 0, score = 0, hintsRemaining = startingHints;
    int extraLives = 0, bonusTime = 0;
    bool doubleNext = false, powerUpUsed = false;
    bool timerStarted = false, timeExpired = false;
    int combo = 0; // consecutive correct guesses in this round
    steady_clock::time_point deadline;

    clearScreen();
    cout << "\nPLAYER: " << player << "\n";
    cout << "MODE: " << modeName << "\n";
    cout << "DIFFICULTY: " << level.name << "\n";
    cout << "MISTAKES ALLOWED: " << level.maxMistakes << "\n";
    cout << "HINTS AVAILABLE: " << hintsRemaining << "\n";
    cout << "HINT: Press ? to reveal ONE hidden letter and receive a clue (-10 points).\n";
    cout << "POWER-UP: Press ! to open the power-up menu (one use).\n";
    cout << "TIMER: " << (timerMode ? "Enabled; starts on first keypress." : "Disabled.") << "\n";
    pauseScreen("Press any key to start the round...");

    while (wrong < level.maxMistakes + extraLives && hidden != word) {
        clearScreen();
        displayHangman(drawingStage(wrong, level.maxMistakes + extraLives));
        cout << "\nWord: "; printWord(hidden);
        cout << "Wrong letters: " << (wrongLetters.empty() ? "None" : wrongLetters) << '\n';
        cout << "Mistakes remaining: " << level.maxMistakes + extraLives - wrong << '\n';
        cout << "Hints remaining: " << hintsRemaining << '\n';
        cout << "Current score: " << score << '\n';

        char guess = timerMode ? getTimedGuess(level.timeLimit + bonusTime, timerStarted, deadline) : getUntimedGuess();
        if (guess == '\0') { timeExpired = true; break; }
        guess = static_cast<char>(tolower(static_cast<unsigned char>(guess)));

        if (guess == '?') { useHint(hidden, word, guessed, hintsRemaining, score); waitMs(800); continue; }
        if (guess == '!') { usePowerUp(extraLives, bonusTime, doubleNext, powerUpUsed, timerMode, timerStarted, deadline); waitMs(900); continue; }
        if (!isalpha(static_cast<unsigned char>(guess))) { cout << "Enter one letter, ? or !.\n"; waitMs(700); continue; }
        if (guessed.find(guess) != string::npos) { cout << "You already guessed that letter!\n"; waitMs(700); continue; }

        guessed += guess;
        if (isInWord(word, guess)) {
            revealLetters(hidden, word, guess);
            int earned = POINTS_CORRECT;
            if (doubleNext) { earned *= 2; doubleNext = false; cout << "DOUBLE POINTS! "; }
            score += earned;
            soundEffect("correct");
            ++combo;
            cout << "Correct! +" << earned << " points. Combo: " << combo << "\n";
            if (combo == 3) { score += 15; cout << "3-GUESS COMBO BONUS: +15!\n"; }
            if (combo == 5) { score += 30; cout << "5-GUESS COMBO BONUS: +30!\n"; combo = 0; }
        } else {
            wrong++;
            combo = 0; // a wrong guess breaks the combo
            if (!wrongLetters.empty()) wrongLetters += ", ";
            wrongLetters += guess;
            score += POINTS_WRONG;
            soundEffect("wrong");
            cout << "Wrong guess! -5 points.\n";
        }
        waitMs(650);
    }

    clearScreen();
    GameResult result;
    result.won = (hidden == word);
    result.timedOut = timeExpired;
    result.wrongGuesses = wrong;
    result.score = score;
    displayHangman(result.won ? drawingStage(wrong, level.maxMistakes + extraLives) : 6);
    cout << "\n================ ROUND RESULT ================\n";
    if (result.won) {
        cout << "CONGRATULATIONS! YOU WON!\n";
        result.score += POINTS_WIN;
        cout << "Winning bonus: +50 points\n";
        if (wrong == 0) { result.score += PERFECT_BONUS; cout << "Perfect game bonus: +25 points\n"; }
        victoryAnimation();
    } else if (timeExpired) {
        cout << "TIME IS UP!\n"; soundEffect("lose");
    } else {
        cout << "GAME OVER!\n"; soundEffect("lose");
    }
    cout << "Correct word: " << word << "\nMistakes: " << wrong
         << "\nFinal score: " << result.score << " points\n";
    string outcome = result.won ? "WIN" : (timeExpired ? "TIME UP" : "LOSS");
    saveHistory(player, modeName, result.score, outcome);
    updateProfile(player, result);
    pauseScreen();
    return result;
}

// ---------------- GAME MODES ----------------

void playClassic() {
    clearScreen();
    cout << "\nHANGMAN GAME MODES\n"
         << "1. Single Player\n"
         << "2. Player vs Player\n"
         << "0. Back to main menu\n";
    int mode = readIntOrBack("Choose mode: ", 1, 2);
    if (mode == 0) return;
    clearScreen();
    string player, word, category;
    if (mode == 1) {
        player = readNameOrBack("Enter player name (0 to go back): ");
        if (player.empty()) return;
        vector<string> words = chooseCategory(category);
        if (words.empty()) return;
        word = words[rand() % words.size()];
    } else {
        string player1 = readNameOrBack("Player 1 name (0 to go back): ");
        if (player1.empty()) return;
        player = readNameOrBack("Player 2 name (0 to go back): ");
        if (player.empty()) return;
        clearScreen();
        cout << player1 << ", enter a secret word for " << player << ".\n";
        word = enterSecretWord();
        clearScreen();
        cout << player << ", it is your turn to guess!\n";
    }
    clearScreen();
    Difficulty level = chooseDifficulty();
    if (level.name == "BACK") return;
    clearScreen();
    cout << "\nHINT SETTINGS\n"
         << "0 = No hints\n"
         << "1 = One hint (reveals one hidden letter + a word clue)\n"
         << "2 = Two hints (each reveals one hidden letter + a word clue)\n"
         << "Each hint costs 10 points.\n";
    int hints;
    while (true) {
        cout << "Choose 0, 1, 2, or 9 to go back: ";
        if (cin >> hints && (hints == 0 || hints == 1 || hints == 2 || hints == 9)) break;
        cout << "Invalid choice. Please enter 0, 1, 2, or 9.\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
    if (hints == 9) return;
    clearScreen();
    cout << "\nTIMER SETTINGS\n1. Enable timer\n2. Disable timer\n0. Back\n";
    int timer = readIntOrBack("Choose timer: ", 1, 2);
    if (timer == 0) return;
    clearScreen();
    playRound(player, word, mode == 1 ? "Single Player" : "Player vs Player", level, timer == 1, hints);
}

void playDailyChallenge() {
    clearScreen();
    cout << "\nDAILY CHALLENGE\n"
         << "A new shared word is selected for today's date.\n"
         << "0. Back to main menu\n\n";
    string player = readNameOrBack("Enter player name (0 to go back): ");
    if (player.empty()) return;
    vector<string> all;
    all.insert(all.end(), animals.begin(), animals.end());
    all.insert(all.end(), movies.begin(), movies.end());
    all.insert(all.end(), countries.begin(), countries.end());
    all.insert(all.end(), programming.begin(), programming.end());
    // The date-based seed makes the daily word identical for players on the same date.
    unsigned int seed = 0;
    for (char c : currentDate()) seed = seed * 31 + static_cast<unsigned char>(c);
    string word = all[seed % all.size()];
    cout << "\nDAILY CHALLENGE: " << currentDate() << "\nOne shared mystery word for today!\n";
    Difficulty level = {"Daily Challenge", 6, 90};
    playRound(player, word, "Daily Challenge", level, true, 1);
}

void playTournament() {
    int count = 0;
    vector<string> players;
    int rounds = 0;
    string category;
    vector<string> words;

    // Step 1: player count. Enter 0 to return to the main menu.
    while (true) {
        clearScreen();
        cout << "\nMULTIPLAYER TOURNAMENT\n"
             << "Choose how many players will compete.\n"
             << "2-6. Number of players\n"
             << "0. Back to main menu\n";
        count = readIntOrBack("Choose player count: ", 2, 6);
        if (count == 0) return;

        // Step 2: player names. Enter 0 to go back to player count.
        players.clear();
        bool goBackToCount = false;
        for (int i = 0; i < count; ++i) {
            clearScreen();
            cout << "\nTOURNAMENT PLAYERS (" << i + 1 << " of " << count << ")\n"
                 << "Enter each player's name.\n"
                 << "Type 0 to go back to player count.\n";
            string name;
            cout << "Player " << i + 1 << " name: ";
            cin >> name;
            if (name == "0") {
                goBackToCount = true;
                break;
            }
            players.push_back(name);
        }
        if (goBackToCount) continue;

        // Step 3: number of rounds. Enter 0 to edit player names.
        clearScreen();
        cout << "\nTOURNAMENT ROUNDS\n"
             << "Choose how many rounds will be played.\n"
             << "1-5. Number of rounds\n"
             << "0. Back to player names\n";
        rounds = readIntOrBack("Choose rounds: ", 1, 5);
        if (rounds == 0) continue;

        // Step 4: category. The category screen's 0 option returns here.
        words = chooseCategory(category);
        if (words.empty()) continue;
        break;
    }

    map<string, int> tournamentScores;
    for (const string& player : players) tournamentScores[player] = 0;

    for (int r = 1; r <= rounds; ++r) {
        clearScreen();
        cout << "\n========== TOURNAMENT ROUND " << r << " of " << rounds << " ==========\n";
        string roundWord = words[rand() % words.size()];
        for (const string& player : players) {
            clearScreen();
            cout << "TOURNAMENT ROUND " << r << "\n"
                 << "Current player: " << player << "\n"
                 << "Pass the keyboard to this player.\n";
            pauseScreen("Press any key when ready...");
            GameResult result = playRound(player, roundWord,
                "Tournament Round " + to_string(r), {"Tournament", 6, 90}, true, 1);
            tournamentScores[player] += result.score;
        }
    }

    clearScreen();
    cout << "\n=============== TOURNAMENT RESULTS ===============\n";
    vector<pair<string, int>> ranking(tournamentScores.begin(), tournamentScores.end());
    sort(ranking.begin(), ranking.end(), [](const pair<string, int>& a, const pair<string, int>& b) {
        return a.second > b.second;
    });
    for (size_t i = 0; i < ranking.size(); ++i)
        cout << i + 1 << ". " << ranking[i].first << " - " << ranking[i].second << " points\n";
    if (!ranking.empty()) {
        cout << "TOURNAMENT WINNER: " << ranking.front().first << "!\n";
        unlockAchievement(ranking.front().first, "Tournament Champion");
        soundEffect("win");
    }
    pauseScreen("Press any key to return to the main menu...");
}

// ---------------- LANDING PAGE ----------------

void setTextColor(WORD color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void showLandingPage() {
    system("cls");

    setTextColor(11);
    cout << "  +==================================================================================+\n";
    cout << "  |                                                                                  |\n";
    setTextColor(14);
    cout << "  |       H   H    AAAAA    N   N    GGGGG    M   M    AAAAA    N   N                |\n";
    cout << "  |       H   H    A   A    NN  N    G        MM MM    A   A    NN  N                |\n";
    cout << "  |       HHHHH    AAAAA    N N N    G  GG    M M M    AAAAA    N N N                |\n";
    cout << "  |       H   H    A   A    N  NN    G   G    M   M    A   A    N  NN                |\n";
    cout << "  |       H   H    A   A    N   N    GGGGG    M   M    A   A    N   N                |\n";
    setTextColor(11);
    cout << "  |                                                                                  |\n";
    cout << "  |                         THE WORD-GUESSING CHALLENGE                              |\n";
    cout << "  |                                                                                  |\n";
    setTextColor(10);
    cout << "  |             GUESS WORDS  *  EARN POINTS  *  UNLOCK ACHIEVEMENTS                  |\n";
    cout << "  |                                                                                  |\n";
    setTextColor(7);
    cout << "  |             [1] CLASSIC GAME       [2] DAILY CHALLENGE                            |\n";
    cout << "  |             [3] TOURNAMENT         [4] PLAYER LEADERBOARD                         |\n";
    cout << "  |                                                                                  |\n";
    setTextColor(14);
    cout << "  |                    +--------------------------+                                    |\n";
    cout << "  |                    |   PRESS ENTER TO START  |                                    |\n";
    cout << "  |                    +--------------------------+                                    |\n";
    cout << "  |                                                                                  |\n";
    setTextColor(11);
    cout << "  +==================================================================================+\n";
    setTextColor(8);
    cout << "\n                         A little word. A big challenge.\n";
    setTextColor(7);
    cout << "\n                         Waiting for Enter..." << flush;

    while (_getch() != '\r') {
        // Wait for Enter to open the main menu.
    }
    setTextColor(7);
    system("cls");
}

// ---------------- MAIN MENU ----------------

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));
    loadProfiles();
    showLandingPage();          // Show the original landing page before the menu.
    while (true) {
        clearScreen();
        cout << "\n              WELCOME TO HANGMAN\n"
             << "=============================================\n"
             << "1. Play Classic Game\n"
             << "2. View Score History\n"
             << "3. Leaderboard\n"
             << "4. Player Profiles\n"
             << "5. Achievements\n"
             << "6. Daily Challenge\n"
             << "7. Multiplayer Tournament\n"
             << "8. Exit\n"
             << "=============================================\n";
        int choice = readInt("\nChoose an option: ", 1, 8);
        if (choice == 1) playClassic();
        else if (choice == 2) displayHistory();
        else if (choice == 3) displayLeaderboard();
        else if (choice == 4) displayProfiles();
        else if (choice == 5) displayAchievements();
        else if (choice == 6) playDailyChallenge();
        else if (choice == 7) playTournament();
        else { cout << "\nThank you for playing Hangman!\n"; break; }
    }
    saveProfiles();
    return 0;
}

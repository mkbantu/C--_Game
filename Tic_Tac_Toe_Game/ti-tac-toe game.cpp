#include <iostream>
#include <cstdlib>
#include <sstream>
#include <windows.h>
#include <fstream>   // Allows us to save and load player information
using namespace std;

// Maximum number of different players that can be stored
const int MAX_PLAYERS = 100;

// Maximum username length is 29 characters
const int NAME_SIZE = 30;

// This structure stores information about each players
struct PlayerStats {
    char username[NAME_SIZE];
    int gamesPlayed;
    int wins;
    int losses;
    int draws;
    int xp;
    int puzzlesSolved;
    bool puzzleCompleted[5];
};

// Main game class
class Tgame {

private:

    char board[3][3];

    // Array for storing all registered players
    PlayerStats players[MAX_PLAYERS];

    int totalPlayers = 0;

    // FUNCTION 1: COPY A USERNAME

    void copyName(char destination[], const char source[]) {
        int i = 0;

        while (source[i] != '\0' && i < NAME_SIZE - 1) {
            destination[i] = source[i];
            i++;
        }

        destination[i] = '\0';
    }

    // FUNCTION 2: COMPARE TWO USERNAMES


    bool sameName(const char a[], const char b[]) {

        int i = 0;

        while (a[i] != '\0' && b[i] != '\0') {

            char first = a[i];
            char second = b[i];

            // Convert uppercase letters into lowercase
            if (first >= 'A' && first <= 'Z') {
                first = first + 32;
            }

            if (second >= 'A' && second <= 'Z') {
                second = second + 32;
            }

            // Compare the letters without considering case
            if (first != second) {
                return false;
            }

            i++;
        }

        return a[i] == b[i];
    }



    // FUNCTION 3: FIND A PLAYER IN THE RECORDS


    int findPlayer(const char username[]) {

        for (int i = 0; i < totalPlayers; i++) {

            if (sameName(players[i].username, username)) {
                return i;
            }
        }

        return -1;
    }


    // FUNCTION 4: REGISTER OR FIND A PLAYER

    int getPlayer(const char username[]) {

        int position = findPlayer(username);

        // If the player already exists, load their saved account
        if (position != -1) {
            cout << "\nWelcome back, "
            << players[position].username
            << "! Your saved progress has been loaded.\n";

            return position;
        }

        // Check whether player storage is full
        if (totalPlayers >= MAX_PLAYERS) {
            cout << "\nPlayer storage is full!\n";
            return -1;
        }

        // Register a new player
        position = totalPlayers;

        copyName(players[position].username, username);

        players[position].gamesPlayed = 0;
        players[position].wins = 0;
        players[position].losses = 0;
        players[position].draws = 0;
        players[position].xp = 0;
        players[position].puzzlesSolved = 0;
        
        for (int i = 0; i < 5; i++) {
            players[position].puzzleCompleted[i] = false;
        }

        totalPlayers++;

        cout << "\nNew player registered successfully!\n";

        return position;
    }


// FUNCTION 5: LOAD PREVIOUS PLAYER RECORDS

void loadRecords() {

    ifstream file("tic_tac_toe_stats.txt");

    if (!file) {
        return;
    }

    totalPlayers = 0;

    string line;

    while (totalPlayers < MAX_PLAYERS && getline(file, line)) {

        if (line.empty()) {
            continue;
        }

        PlayerStats p = {};

        stringstream record(line);

        // Read the original seven fields
        if (!(record >> p.username
                     >> p.gamesPlayed
                     >> p.wins
                     >> p.losses
                     >> p.draws
                     >> p.xp
                     >> p.puzzlesSolved)) {

            continue;
        }

        // Initially make all five puzzles available
        for (int i = 0; i < 5; i++) {
            p.puzzleCompleted[i] = false;
        }

        // Read the five new puzzle completion records
        bool hasPuzzleRecords = true;

        for (int i = 0; i < 5; i++) {

            int completed;

            if (!(record >> completed)) {
                hasPuzzleRecords = false;
                break;
            }

            p.puzzleCompleted[i] = (completed == 1);
        }

        // Old records only stored one puzzle.
        // Protect the old puzzle's reward from being earned again.
        if (!hasPuzzleRecords && p.puzzlesSolved > 0) {
            p.puzzleCompleted[0] = true;
        }

        players[totalPlayers] = p;
        totalPlayers++;
    }

    file.close();
}


// FUNCTION 6: SAVE PLAYER RECORDS

void saveRecords() {

    ofstream file("tic_tac_toe_stats.txt");

    if (!file) {
        cout << "\nUnable to save player records!\n";
        return;
    }

    for (int i = 0; i < totalPlayers; i++) {

        file << players[i].username << " "
             << players[i].gamesPlayed << " "
             << players[i].wins << " "
             << players[i].losses << " "
             << players[i].draws << " "
             << players[i].xp << " "
             << players[i].puzzlesSolved;

        // Save the completion status of all five puzzles
        for (int j = 0; j < 5; j++) {
            file << " " << players[i].puzzleCompleted[j];
        }

        file << endl;
    }

    file.close();
}


    // FUNCTION 7: GET USERNAME


    void enterUsername(char username[]) {
    	
    	system("cls");
        cout << "\nEnter the username (no spaces): ";

        cin.width(NAME_SIZE);
        cin >> username;
    }


    // FUNCTION 8: SAFE INTEGER INPUT


    int readNumber(const char message[]) {

        int number;

        while (true) {

            cout << message;
            cin >> number;

            if (cin.fail()) {

                cin.clear();
                cin.ignore(1000, '\n');

                cout << "\nInvalid input! Enter a number.\n";
                continue;
            }

            return number;
        }
    }


    // FUNCTION 9: INITIALIZE THE BOARD


    void initializeBoard() {

        char numbers[3][3] = {
            {'1', '2', '3'},
            {'4', '5', '6'},
            {'7', '8', '9'}
        };

        for (int i = 0; i < 3; i++) {

            for (int j = 0; j < 3; j++) {

                board[i][j] = numbers[i][j];
            }
        }
    }


    // FUNCTION 10: DISPLAY THE BOARD


    void displayBoard() {

        cout << "\n";

        for (int i = 0; i < 3; i++) {

            for (int j = 0; j < 3; j++) {

                cout << "  " << board[i][j];

                if (j < 2) {
                    cout << " |";
                }
            }

            cout << endl;

            if (i < 2) {
                cout << " ---+---+---\n";
            }
        }

        cout << endl;
    }


    // FUNCTION 11: CHECK WHETHER A PLAYER HAS WON


    bool hasWon(char mark) {

        // Check all three rows
        for (int i = 0; i < 3; i++) {

            if (board[i][0] == mark &&
            board[i][1] == mark &&
            board[i][2] == mark) {

                return true;
            }
        }

        // Check all three columns
        for (int j = 0; j < 3; j++) {

            if (board[0][j] == mark &&
            board[1][j] == mark &&
            board[2][j] == mark) {

                return true;
            }
        }

        // Check the two diagonals
        if (board[0][0] == mark &&
        board[1][1] == mark &&
        board[2][2] == mark) {

            return true;
        }

        if (board[0][2] == mark &&
        board[1][1] == mark &&
        board[2][0] == mark) {

            return true;
        }

        return false;
    }


    // FUNCTION 12: CHECK FOR A DRAW


    bool boardFull() {

        for (int i = 0; i < 3; i++) {

            for (int j = 0; j < 3; j++) {

                // Numbers indicate empty positions
                if (board[i][j] >= '1' &&
                board[i][j] <= '9') {

                    return false;
                }
            }
        }

        return true;
    }


    // FUNCTION 13: CHECK GAME RESULT


    char checkWinner() {

        if (hasWon('X')) {
            return 'X';
        }

        if (hasWon('O')) {
            return 'O';
        }

        if (boardFull()) {
            return 'D';
        }

        return ' ';
    }


    // FUNCTION 14: HUMAN PLAYER MOVE


    void playerMove(char mark, const char username[]) {

        int option;

        while (true) {

            cout << "\n" << username
            << " (" << mark << ") choose your position: ";

            cin >> option;

            if (cin.fail()) {

                cin.clear();
                cin.ignore(1000, '\n');

                cout << "Invalid input! Enter a number.\n";
                continue;
            }

            if (option < 1 || option > 9) {

                cout << "Choose a position between 1 and 9.\n";
                continue;
            }

            int row = (option - 1) / 3;
            int col = (option - 1) % 3;

            // Check whether the selected position is empty
            if (board[row][col] >= '1' &&
            board[row][col] <= '9') {

                board[row][col] = mark;
                break;
            }

            cout << "Position already occupied! Try again.\n";
        }
    }


    // FUNCTION 15: FIND AN IMMEDIATE WINNING MOVE


    int findWinningMove(char mark) {

        for (int i = 0; i < 3; i++) {

            for (int j = 0; j < 3; j++) {

                if (board[i][j] >= '1' &&
                board[i][j] <= '9') {

                    char previous = board[i][j];

                    // Temporarily place the selected mark
                    board[i][j] = mark;

                    bool winning = hasWon(mark);

                    // Restore the original position
                    board[i][j] = previous;

                    if (winning) {
                        return i * 3 + j + 1;
                    }
                }
            }
        }

        return -1;
    }


    // FUNCTION 16: MINIMAX ALGORITHM


    int minimax(bool maximizing, int depth) {

        // Computer uses O and tries to maximize its score
        if (hasWon('O')) {
            return 10 - depth;
        }

        // Human uses X and tries to minimize the score
        if (hasWon('X')) {
            return depth - 10;
        }

        if (boardFull()) {
            return 0;
        }

        if (maximizing) {

            int bestScore = -1000;

            for (int i = 0; i < 3; i++) {

                for (int j = 0; j < 3; j++) {

                    if (board[i][j] >= '1' &&
                    board[i][j] <= '9') {

                        char previous = board[i][j];

                        board[i][j] = 'O';

                        int score = minimax(false, depth + 1);

                        board[i][j] = previous;

                        if (score > bestScore) {
                            bestScore = score;
                        }
                    }
                }
            }

            return bestScore;
        }

        else {

            int bestScore = 1000;

            for (int i = 0; i < 3; i++) {

                for (int j = 0; j < 3; j++) {

                    if (board[i][j] >= '1' &&
                    board[i][j] <= '9') {

                        char previous = board[i][j];

                        board[i][j] = 'X';

                        int score = minimax(true, depth + 1);

                        board[i][j] = previous;

                        if (score < bestScore) {
                            bestScore = score;
                        }
                    }
                }
            }

            return bestScore;
        }
    }


    // FUNCTION 17: EASY AI


    int easyAI() {

        int available[9];
        int count = 0;

        // Collect all available positions
        for (int i = 0; i < 3; i++) {

            for (int j = 0; j < 3; j++) {

                if (board[i][j] >= '1' &&
                board[i][j] <= '9') {

                    available[count] = i * 3 + j + 1;
                    count++;
                }
            }
        }

        // Choose a random available position
        if (count > 0) {
            return available[rand() % count];
        }

        return -1;
    }


    // FUNCTION 18: MEDIUM AI


    int mediumAI() {

        // First, check whether the computer can win
        int move = findWinningMove('O');

        if (move != -1) {
            return move;
        }

        // Secondly, prevent the human from winning
        move = findWinningMove('X');

        if (move != -1) {
            return move;
        }

        // Otherwise choose a random available position
        return easyAI();
    }


    // FUNCTION 19: HARD AI


    int hardAI() {

        int bestScore = -1000;
        int bestMove = -1;

        for (int i = 0; i < 3; i++) {

            for (int j = 0; j < 3; j++) {

                if (board[i][j] >= '1' &&
                board[i][j] <= '9') {

                    char previous = board[i][j];

                    // Test the computer's move
                    board[i][j] = 'O';

                    int score = minimax(false, 0);

                    // Restore the board
                    board[i][j] = previous;

                    if (score > bestScore) {

                        bestScore = score;
                        bestMove = i * 3 + j + 1;
                    }
                }
            }
        }

        return bestMove;
    }


    // FUNCTION 20: COMPUTER MOVE


    void computerMove(int difficulty) {

        int position;

        if (difficulty == 1) {

            position = easyAI();
        }

        else if (difficulty == 2) {

            position = mediumAI();
        }

        else {

            position = hardAI();
        }

        if (position != -1) {

            int row = (position - 1) / 3;
            int col = (position - 1) % 3;

            board[row][col] = 'O';

            cout << "\nComputer selected position: "
            << position << endl;
        }
    }


    // FUNCTION 21: CALCULATE PLAYER LEVEL


    int calculateLevel(int xp) {

        return xp / 100 + 1;
    }


    // FUNCTION 22: DISPLAY PLAYER LEVEL


    void displayLevel(int xp) {

        int level = calculateLevel(xp);

        cout << "\nLevel: " << level;

        if (level == 1) {
            cout << " Beginner";
        }

        else if (level == 2) {
            cout << " Learner";
        }

        else if (level == 3) {
            cout << " Strategist";
        }

        else if (level == 4) {
            cout << " Advanced Player";
        }

        else if (level == 5) {
            cout << " Expert";
        }

        else {
            cout << " Master";
        }

        cout << "\nExperience Points: " << xp;

        cout << "\nXP needed for next level: "
        << 100 - (xp % 100) << endl;
    }


    // FUNCTION 23: DISPLAY PLAYER STATISTICS


    void displayStatistics(int index) {
    	
    	system("cls");
        cout << "\n================================\n";
        cout << "       PLAYER STATISTICS";
        cout << "\n================================\n";

        cout << "\n "
        << players[index].username;

        cout << "\nGames played: "
        << players[index].gamesPlayed;

        cout << "\nGames won: "
        << players[index].wins;

        cout << "\nGames lost: "
        << players[index].losses;

        cout << "\nDraws: "
        << players[index].draws;

        cout << "\nPuzzles solved: "
        << players[index].puzzlesSolved;

        displayLevel(players[index].xp);

        cout << "\n================================\n";
    }

// FUNCTION 24: UPDATE GAME STATISTICS

void updateResults(int first, int second,
                   char result, bool computerMode,
                   int difficulty) {

    // Record the completed game
    players[first].gamesPlayed++;

    if (!computerMode) {
        players[second].gamesPlayed++;
    }

    // CASE 1: THE GAME IS A DRAW
    if (result == 'D') {

        players[first].draws++;
        players[first].xp += 5;

        if (!computerMode) {
            players[second].draws++;
            players[second].xp += 5;
        }
    }

    // CASE 2: PLAYER 1 WINS
    else if (result == 'X') {

        players[first].wins++;

        if (computerMode) {

            // XP depends on computer difficulty
            players[first].xp += difficulty * 10;
        }
        else {

            players[first].xp += 20;

            players[second].losses++;
            players[second].xp += 2;
        }
    }

    // CASE 3: PLAYER 2 OR COMPUTER WINS
    else if (result == 'O') {

        if (computerMode) {

            players[first].losses++;
            players[first].xp += 2;
        }
        else {

            players[second].wins++;
            players[first].losses++;

            players[second].xp += 20;
            players[first].xp += 2;
        }
    }

    // Save all updated records
    saveRecords();
}
    // FUNCTION 25: PLAY A COMPLETE MATCH


    void playMatch(int first, int second,
    bool computerMode, int difficulty) {

        // Store the decisions about playing another match
        char choice1 = 'N';
        char choice2 = 'N';

        // Repeat matches according to the players' decisions
        do {

            initializeBoard();

            char result = ' ';

            // Player 1 always uses X
            // Player 2 or the computer uses O

            for (int turn = 0; turn < 9; turn++) {

                system("cls");

                cout << "\n================================\n";
                cout << "          TIC TAC TOE";
                cout << "\n================================\n";

                displayBoard();

                if (turn % 2 == 0) {

                    // Human player always uses X
                    playerMove('X', players[first].username);
                }

                else {

                    if (computerMode) {

                        cout << "\nComputer is thinking...\n";

                        computerMove(difficulty);
                    }

                    else {

                        // Second human player uses O
                        playerMove('O', players[second].username);
                    }
                }
                // Check whether the game has finished
                result = checkWinner();

                if (result != ' ') {
                    break;
                }
            }

            system("cls");

            cout << "\n================================\n";
            cout << "          GAME RESULT";
            cout << "\n================================\n";

            displayBoard();

            if (result == 'D') {
                cout << "\nThe game is a draw!\n";
            }

            else if (result == 'X') {
                cout << "\n" << players[first].username
                << " wins!\n";
            }

            else {

                if (computerMode) {
                    cout << "\nComputer wins!\n";
                }

                else {
                    cout << "\n" << players[second].username
                    << " wins!\n";
                }
            }
            
            // Update statistics and award XP for the completed game
            updateResults(first, second, result, computerMode, difficulty);

            cout << "\n========== UPDATED PLAYER PROGRESS ==========\n";

            if (computerMode) {

                // Human player versus computer
                cout << "\n " << players[first].username << "\n";
                cout << "---------------------------------------------\n";

                displayLevel(players[first].xp);
            }
            else {

                // Human player versus human player
                cout << "\n " << players[first].username << "\n";
                cout << "---------------------------------------------\n";

                displayLevel(players[first].xp);

                cout << "\n " << players[second].username << "\n";
                cout << "---------------------------------------------\n";

                displayLevel(players[second].xp);
            }

            cout << "\n=============================================\n";

            // ========================================
            // ASK WHETHER TO PLAY ANOTHER MATCH
            // ========================================

            if (computerMode) {

                // Only the human player makes the decision
                do {
                    cout << "\n" << players[first].username
                    << ", do you want to play another match? (Y/N): ";

                    cin >> choice1;

                    if (choice1 != 'Y' && choice1 != 'y' &&
                    choice1 != 'N' && choice1 != 'n') {

                        cout << "Invalid choice! Enter Y or N.\n";
                    }

                } while (choice1 != 'Y' && choice1 != 'y' &&
                choice1 != 'N' && choice1 != 'n');

                // Computer mode does not need a second decision
                choice2 = 'N';

            }

            else {

                // First human player makes a decision
                do {
                    cout << "\n" << players[first].username
                    << ", do you want to play another match? (Y/N): ";

                    cin >> choice1;

                    if (choice1 != 'Y' && choice1 != 'y' &&
                    choice1 != 'N' && choice1 != 'n') {

                        cout << "Invalid choice! Enter Y or N.\n";
                    }

                } while (choice1 != 'Y' && choice1 != 'y' &&
                choice1 != 'N' && choice1 != 'n');

                // Second human player makes a decision
                do {
                    cout << "\n" << players[second].username
                    << ", do you want to play another match? (Y/N): ";

                    cin >> choice2;

                    if (choice2 != 'Y' && choice2 != 'y' &&
                    choice2 != 'N' && choice2 != 'n') {

                        cout << "Invalid choice! Enter Y or N.\n";
                    }

                } while (choice2 != 'Y' && choice2 != 'y' &&
                choice2 != 'N' && choice2 != 'n');
            }

            // Display the decisions
            if ((choice1 == 'Y' || choice1 == 'y') &&
            (choice2 == 'Y' || choice2 == 'y')) {

                cout << "\nBoth players agreed!";
                cout << "\nStarting another match...\n";

            }

            else {

                cout << "\nThe decision to continue was not agreed upon.";
                cout << "\nReturning to the menu...\n";
            }

        } while (
        (choice1 == 'Y' || choice1 == 'y') &&
        (choice2 == 'Y' || choice2 == 'y')
        );

    }

    // FUNCTION 26: ACHIEVEMENTS

    void showAchievements(int index) {
    	
    	system("cls");
        cout << "\n================================\n";
        cout << "         ACHIEVEMENTS";
        cout << "\n================================\n";

        int wins = players[index].wins;

        if (wins >= 1) {
            cout << "[UNLOCKED] First Victory\n";
        }
        else {
            cout << "[LOCKED] First Victory - Win 1 game\n";
        }

        if (wins >= 5) {
            cout << "[UNLOCKED] Rising Star\n";
        }
        else {
            cout << "[LOCKED] Rising Star - Win 5 games\n";
        }

        if (wins >= 10) {
            cout << "[UNLOCKED] Champion\n";
        }
        else {
            cout << "[LOCKED] Champion - Win 10 games\n";
        }

        if (players[index].puzzlesSolved >= 5) {
            cout << "[UNLOCKED] Puzzle Solver\n";
        }
        else {
            cout << "[LOCKED] Puzzle Solver - Solve 5 puzzles\n";
        }

        if (players[index].gamesPlayed >= 50) {
            cout << "[UNLOCKED] Dedicated Player\n";
        }
        else {
            cout << "[LOCKED] Dedicated Player - Play 50 games\n";
        }

        cout << "\n================================\n";
    }

    // FUNCTION 27: LOCAL LEADERBOARD

    void showLeaderboard() {
    	
    	system("cls");
        cout << "\n================================\n";
        cout << "          LEADERBOARD";
        cout << "\n================================\n";

        if (totalPlayers == 0) {

            cout << "\nNo players registered yet.\n";
            return;
        }

        // Store player positions for sorting
        int order[MAX_PLAYERS];

        for (int i = 0; i < totalPlayers; i++) {
            order[i] = i;
        }

        // Sort players by XP from highest to lowest
        for (int i = 0; i < totalPlayers - 1; i++) {

            for (int j = i + 1; j < totalPlayers; j++) {

                if (players[order[j]].xp >
                players[order[i]].xp) {

                    int temp = order[i];

                    order[i] = order[j];
                    order[j] = temp;
                }
            }
        }

        cout << "\nRANK\tUSERNAME\tWINS\tXP\n";

        for (int i = 0; i < totalPlayers; i++) {

            int p = order[i];

            cout << i + 1 << "\t"
            << players[p].username << "\t\t"
            << players[p].wins << "\t"
            << players[p].xp << endl;
        }

        cout << "\n================================\n";
    }

// FUNCTION 28: PUZZLE MODE

void puzzleMode(int index) {
	
	system("cls");
    // Five different Tic Tac Toe puzzles
    const char puzzles[5][3][3] = {

        // PUZZLE 1
        {
            {'X', 'O', 'X'},
            {'O', 'X', '6'},
            {'O', '8', '9'}
        },

        // PUZZLE 2
        {
            {'X', 'X', '3'},
            {'O', 'O', '6'},
            {'7', '8', '9'}
        },

        // PUZZLE 3
        {
            {'O', 'O', 'X'},
            {'4', 'X', '6'},
            {'7', 'O', '9'}
        },

        // PUZZLE 4
        {
            {'O', 'X', 'O'},
            {'4', 'X', 'O'},
            {'7', '8', '9'}
        },

        // PUZZLE 5
        {
            {'O', 'O', '3'},
            {'4', 'O', '6'},
            {'X', 'X', '9'}
        }
    };

    // Correct answers for the five puzzles
    const int correctAnswers[5] = {
        9, 3, 7, 8, 9
    };

    //function 28: puzzle mode
    int choice;

    while (true) {

        system("cls");

        cout << "\n================================\n";
        cout << "          PUZZLE MODE";
        cout << "\n================================\n";

        cout << "\nSolve five different puzzles.";
        cout << "\nEach puzzle rewards 15 XP only once.\n";

        // Display all five puzzles
        for (int i = 0; i < 5; i++) {

            cout << "\nPuzzle " << i + 1 << " - ";

            if (players[index].puzzleCompleted[i]) {
                cout << "COMPLETED";
            }
            else {
                cout << "AVAILABLE";
            }
        }

        cout << "\n\n6. Return to Player Menu\n";

        choice = readNumber("\nChoose a puzzle: ");

        // Return to player menu
        if (choice == 6) {
            return;
        }

        // Validate puzzle selection
        if (choice < 1 || choice > 5) {

            cout << "\nInvalid choice! Choose between 1 and 6.\n";

            continue;
        }

        // Convert selection into array index
        int puzzleIndex = choice - 1;

        // Prepare the selected puzzle
        for (int i = 0; i < 3; i++) {

            for (int j = 0; j < 3; j++) {

                board[i][j] = puzzles[puzzleIndex][i][j];
            }
        }

        system("cls");

        cout << "\n================================\n";
        cout << "          PUZZLE " << choice;
        cout << "\n================================\n";

        cout << "\nYour symbol is X.";
        cout << "\nFind the position that completes your winning line.\n";

        displayBoard();

        int answer = readNumber("\nEnter your answer: ");

        if (answer < 1 || answer > 9) {

            cout << "\nInvalid position! Choose between 1 and 9.\n";

            continue;
        }

        int row = (answer - 1) / 3;
        int col = (answer - 1) % 3;

        // Check whether the selected position is empty
        if (!(board[row][col] >= '1' &&
              board[row][col] <= '9')) {

            cout << "\nThat position is already occupied!\n";

            continue;
        }

        // Check the answer
        if (answer == correctAnswers[puzzleIndex]) {

            cout << "\nCorrect! You solved Puzzle "
                 << choice << "!\n";

            // Check whether this puzzle has already rewarded XP
            if (!players[index].puzzleCompleted[puzzleIndex]) {

                players[index].puzzleCompleted[puzzleIndex] = true;

                players[index].puzzlesSolved++;

                players[index].xp += 15;

                cout << "\nCongratulations! You earned 15 XP!\n";

                saveRecords();
            }

            else {

                cout << "\nYou already completed this puzzle.\n";
                cout << "You cannot earn XP from it again.\n";
            }
        }

        else {

            cout << "\nIncorrect answer! Try again another time.\n";
        }

        displayLevel(players[index].xp);

        cout << "\nPress ENTER to continue...";
        cin.ignore(1000, '\n');
        cin.get();
    }
}

    // FUNCTION 29: PLAYER PROFILE MENU

    void playerMenu() {
    	
    	system("cls");
        char username[NAME_SIZE];

        enterUsername(username);

        int index = getPlayer(username);

        if (index == -1) {
            return;
        }

        saveRecords();

        int choice;

        do {

            system("cls");

            cout << "\n================================\n";
            cout << "        PLAYER MENU";
            cout << "\n================================\n";

            cout << "\nWelcome, " << username << "!\n";

            displayLevel(players[index].xp);

            cout << "\n1. Play Two Players";
            cout << "\n2. Play Against Computer";
            cout << "\n3. Player Statistics";
            cout << "\n4. Achievements";
            cout << "\n5. Puzzle Mode";
            cout << "\n6. Leaderboard";
            cout << "\n7. Change Player / Main Menu";

            cout << "\n\nChoose an option: ";

            choice = readNumber("");

            if (choice == 1) {

                char secondName[NAME_SIZE];

                enterUsername(secondName);

                // Prevent a player from playing against themselves
                while (sameName(username, secondName)) {

                    cout << "\nChoose a different username for Player 2.\n";

                    enterUsername(secondName);
                }

                int second = getPlayer(secondName);

                if (second != -1) {

                    playMatch(index, second, false, 0);
                }
            }

            else if (choice == 2) {
            	
            	system("cls");
                cout << "\n================================\n";
                cout << "       CHOOSE DIFFICULTY";
                cout << "\n================================\n";

                cout << "\n1. Easy";
                cout << "\n2. Medium";
                cout << "\n3. Hard";

                int difficulty;

                do {

                    difficulty = readNumber("\nChoose difficulty: ");

                    if (difficulty < 1 || difficulty > 3) {
                        cout << "Choose between 1 and 3.\n";
                    }

                } while (difficulty < 1 || difficulty > 3);

                playMatch(index, -1, true, difficulty);
            }

            else if (choice == 3) {

                displayStatistics(index);

                cout << "\nPress ENTER to continue...";
                cin.ignore(1000, '\n');
                cin.get();
            }

            else if (choice == 4) {

                showAchievements(index);

                cout << "\nPress ENTER to continue...";
                cin.ignore(1000, '\n');
                cin.get();
            }

            else if (choice == 5) {

                puzzleMode(index);

                cout << "\nPress ENTER to continue...";
                cin.ignore(1000, '\n');
                cin.get();
            }

            else if (choice == 6) {

                showLeaderboard();

                cout << "\nPress ENTER to continue...";
                cin.ignore(1000, '\n');
                cin.get();
            }

            else if (choice != 7) {

                cout << "\nInvalid choice!\n";
            }

        } while (choice != 7);
    }

public:

    // CONSTRUCTOR

    Tgame() {

        // Load previously saved player information
        loadRecords();

        // Initialize the game board
        initializeBoard();
    }

    // FUNCTION 30: MAIN GAME MENU

    void playGame() {

        int choice;

        HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

        // Console color definitions
        const int WHITE = 15;
        const int CYAN = 11;
        const int GOLD = 14;
        const int GREEN = 10;
        const int RED = 12;
        const int GRAY = 8;

        // Set console window title
        SetConsoleTitleA("Tic Tac Toe | Player Arena");

        // Dark background with bright text
        system("color 0F");

        do {

            system("cls");

            // =========================================
            // TOP BORDER AND GAME BRANDING
            // =========================================

            SetConsoleTextAttribute(console, CYAN);

            cout << "\n\n";
            cout << "  +----------------------------------------------------------+\n";
            cout << "  |                                                          |\n";
            cout << "  |                  T I C   T A C   T O E                   |\n";
            cout << "  |                                                          |\n";
            cout << "  |                           GAME                           |\n";
            cout << "  |                                                          |\n";
            cout << "  +----------------------------------------------------------+\n";

            // =========================================
            // WELCOME MESSAGE
            // =========================================

            SetConsoleTextAttribute(console, GOLD);

            cout << "\n";
            cout << "                  WELCOME TO THE GAME!\n";

            SetConsoleTextAttribute(console, WHITE);

            cout << "\n";
            cout << "          Every move matters. Every match counts.\n";
            cout << "\n";
            cout << "       Challenge a friend or compete against the AI.\n";
            cout << "       Earn experience, solve puzzles and climb\n";
            cout << "                    the leaderboard.\n";

            // =========================================
            // TIC TAC TOE VISUAL
            // =========================================

            SetConsoleTextAttribute(console, CYAN);

            cout << "\n\n";
            cout << "                         X  |  O  |  X\n";
            cout << "                       -----+-----+-----\n";
            cout << "                         O  |  X  |  O\n";
            cout << "                       -----+-----+-----\n";
            cout << "                         X  |  O  |  X\n";

            // =========================================
            // MAIN MENU
            // =========================================

            SetConsoleTextAttribute(console, GOLD);

            cout << "\n\n";
            cout << "  +----------------------------------------------------------+\n";
            cout << "  |                       MAIN MENU                          |\n";
            cout << "  +----------------------------------------------------------+\n";

            SetConsoleTextAttribute(console, GREEN);

            cout << "  |                                                          |\n";
            cout << "  |       [1]  PLAY GAME / PLAYER ACCOUNT                    |\n";

            SetConsoleTextAttribute(console, CYAN);

            cout << "  |                                                          |\n";
            cout << "  |       [2]  GLOBAL LEADERBOARD                            |\n";

            SetConsoleTextAttribute(console, RED);

            cout << "  |                                                          |\n";
            cout << "  |       [3]  EXIT GAME                                     |\n";

            SetConsoleTextAttribute(console, GOLD);

            cout << "  |                                                          |\n";
            cout << "  +----------------------------------------------------------+\n";

            // =========================================
            // PLAYER INPUT
            // =========================================

            SetConsoleTextAttribute(console, WHITE);

            cout << "\n";
            cout << "          Select an option to continue.\n";

            SetConsoleTextAttribute(console, GOLD);

            choice = readNumber("\n                 YOUR CHOICE: ");

            // =========================================
            // MENU OPERATIONS
            // =========================================

if (choice == 1) {
    // Restore the original console colour
    SetConsoleTextAttribute(console, 7);

    playerMenu();
}
else if (choice == 2) {
    // Restore the original console colour
    SetConsoleTextAttribute(console, 7);

    showLeaderboard();

    cout << "\nPress ENTER to continue...";
    cin.ignore(1000, '\n');
    cin.get();
}

            else if (choice == 3) {

                saveRecords();

                system("cls");

                SetConsoleTextAttribute(console, CYAN);

                cout << "\n\n";
                cout << "  +----------------------------------------------------------+\n";
                cout << "  |                                                          |\n";
                cout << "  |                    THANK YOU FOR PLAYING                 |\n";
                cout << "  |                                                          |\n";

                SetConsoleTextAttribute(console, GREEN);

                cout << "  |                 Keep thinking. Keep improving.           |\n";

                SetConsoleTextAttribute(console, CYAN);

                cout << "  |                                                          |\n";
                cout << "  +----------------------------------------------------------+\n";

                SetConsoleTextAttribute(console, WHITE);
            }

            else {

                SetConsoleTextAttribute(console, RED);

                cout << "\n\n";
                cout << "          Invalid option! Please choose 1, 2 or 3.\n";

                SetConsoleTextAttribute(console, GRAY);

                cout << "\n          Press ENTER to try again...";

                cin.ignore(1000, '\n');
                cin.get();
            }

        } while (choice != 3);

        // Restore normal text color
        SetConsoleTextAttribute(console, WHITE);
    }

};


// MAIN FUNCTION

int main() {

    Tgame game;

    // Start the game
    game.playGame();

    return 0;
}
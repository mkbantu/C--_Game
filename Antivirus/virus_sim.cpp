#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <chrono>
#include <thread>
#include <random>
#include <atomic>
#include <mutex>
#include <vector>
#include <sys/ioctl.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <signal.h>
#include <sys/wait.h>

namespace fs = std::filesystem;
using namespace std;

const string vaultName = ".hidden_vault";

const string RESET  = "\033[0m";
const string GREEN  = "\033[1;32m";
const string DIM    = "\033[2;32m";
const string CLEAR  = "\033[2J\033[H";
const string HIDE_CURSOR = "\033[?25l";
const string SHOW_CURSOR = "\033[?25h";

struct TermSize { int rows; int cols; };

TermSize getTerminalSize()
{
    struct winsize w;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == 0)
        return { (int)w.ws_row, (int)w.ws_col };
    return { 30, 80 };
}

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
atomic<bool> keepRain{true};
mutex coutMutex;

string randomChar()
{
    const string chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789@#$%^&*()-_=+[]{}|;:,.<>?/~`";
    uniform_int_distribution<int> dist(0, (int)chars.size() - 1);
    return string(1, chars[dist(rng)]);
}

struct Column {
    int x, y, speed, length, counter;
    bool active;
};

vector<Column> columns;

void initColumns(int cols, int rows)
{
    columns.clear();
    uniform_int_distribution<int> xDist(0, cols - 1);
    uniform_int_distribution<int> speedDist(1, 3);
    uniform_int_distribution<int> lenDist(5, rows);
    for (int i = 0; i < cols / 2; ++i)
    {
        Column c;
        c.x = xDist(rng);
        c.y = -lenDist(rng);
        c.speed = speedDist(rng);
        c.length = lenDist(rng);
        c.counter = 0;
        c.active = true;
        columns.push_back(c);
    }
}

void drawMatrix(TermSize ts)
{
    string frame;
    frame += CLEAR;

    for (auto &col : columns)
    {
        if (!col.active) continue;

        col.counter++;
        if (col.counter < col.speed) continue;
        col.counter = 0;

        col.y++;
        if (col.y > ts.rows + col.length)
        {
            col.y = -col.length;
            col.x = rng() % ts.cols;
            col.speed = 1 + rng() % 3;
            col.length = 5 + rng() % ts.rows;
        }

        for (int i = 0; i < col.length; ++i)
        {
            int charY = col.y - i;
            if (charY < 0 || charY >= ts.rows) continue;
            frame += "\033[" + to_string(charY + 1) + ";" + to_string(col.x + 1) + "H";
            if (i == 0)
                frame += GREEN + randomChar() + RESET;
            else
                frame += DIM + randomChar() + RESET;
        }
    }

    lock_guard<mutex> lock(coutMutex);
    cout << frame << flush;
}

void matrixRainThread(TermSize ts)
{
    initColumns(ts.cols, ts.rows);
    while (keepRain.load())
    {
        drawMatrix(ts);
        this_thread::sleep_for(chrono::milliseconds(40));
    }
}

void typewriter(const string &text, int ms = 40)
{
    lock_guard<mutex> lock(coutMutex);
    cout << CLEAR << HIDE_CURSOR;
    for (char c : text)
    {
        cout << GREEN << c << RESET << flush;
        this_thread::sleep_for(chrono::milliseconds(ms));
    }
    cout << "\n";
}

void moveAndHide(const fs::path &root, const fs::path &file, const fs::path &vaultRoot)
{
    fs::path rel = fs::relative(file, root);
    fs::path destDir = vaultRoot / rel.parent_path();
    fs::path destFile = destDir / (string(".") + rel.filename().string());

    fs::create_directories(destDir);
    fs::rename(file, destFile);
    cout << GREEN << "[+] MOVED & HIDDEN: " << RESET << rel << "\n";
}

void startBeepDaemon(const fs::path &vaultRoot)
{
    // Make sure vault directory exists first
    fs::create_directories(vaultRoot);

    // Duplicate stdout fd BEFORE fork so child can write to the terminal
    // even after setsid() detaches from controlling terminal
    int ttyFd = dup(STDOUT_FILENO);
    if (ttyFd < 0)
    {
        cerr << "[!] WARNING: Could not duplicate stdout for beep daemon\n";
        return;
    }

    pid_t beepPid = fork();

    if (beepPid == -1)
    {
        // fork failed - just continue without beep daemon
        close(ttyFd);
        cerr << "[!] WARNING: Could not start beep daemon (fork failed)\n";
        return;
    }

    if (beepPid == 0)
    {
        // Child process: beep forever until killed by antivirus
        // Detach from parent so it survives after virus_sim exits
        setsid();

        // Close inherited stdin/stdout/stderr
        close(0);
        close(1);
        close(2);

        while (true)
        {
            write(ttyFd, "\a", 1);
            sleep(1);
        }

        close(ttyFd);
        _exit(0);
    }
    else
    {
        // Parent: save PID so antivirus can kill it
        close(ttyFd); // parent doesn't need it
        fs::path pidFile = vaultRoot / ".beep_pid";
        ofstream out(pidFile);
        if (out)
        {
            out << beepPid;
            out.close();
            cout << GREEN << "[+] BEEP DAEMON STARTED (PID: " << beepPid << ")" << RESET << "\n";
        }
        else
        {
            cerr << "[!] WARNING: Could not write PID file\n";
        }
    }
}

int main()
{
    TermSize ts = getTerminalSize();
    cout << CLEAR << HIDE_CURSOR;

    fs::path root = fs::current_path();
    fs::path vaultRoot = root / vaultName;
    string vaultPrefix = vaultRoot.string();

    // Start beep daemon BEFORE rain thread
    startBeepDaemon(vaultRoot);

    // Start background Matrix rain filling screen
    thread rainThread(matrixRainThread, ts);

    {
        lock_guard<mutex> lock(coutMutex);
        cout << "\033[" << (ts.rows/2) << ";" << (ts.cols/2 - 20) << "H";
        cout << GREEN << "SYSTEM INFILTRATION MODULE v1.0" << RESET << "\n";
        cout << DIM << "SCANNING FILESYSTEM..." << RESET << flush;
    }
    this_thread::sleep_for(chrono::milliseconds(800));

    int moved = 0;

    for (const auto &entry : fs::recursive_directory_iterator(root))
    {
        if (entry.path().string().rfind(vaultPrefix, 0) == 0)
            continue;

        if (!entry.is_regular_file() || entry.path().extension() != ".txt")
            continue;

        if (entry.path().filename().string().rfind(".", 0) == 0)
            continue;

        moveAndHide(root, entry.path(), vaultRoot);
        moved++;
        this_thread::sleep_for(chrono::milliseconds(50));
    }

    // Stop rain
    keepRain.store(false);
    rainThread.join();

    cout << CLEAR << SHOW_CURSOR;
    typewriter("INFECTION SEQUENCE COMPLETE", 50);
    cout << GREEN << "[+] FILES MOVED TO VAULT: " << RESET << moved << "\n";
    cout << GREEN << "> BEEPING WILL CONTINUE UNTIL YOU RUN ANTIVIRUS." << RESET << "\n";

    return 0;
}

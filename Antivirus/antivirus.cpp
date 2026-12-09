#include <algorithm>
#include <atomic>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <mutex>
#include <random>
#include <string>
#include <thread>
#include <vector>

#ifdef _MSC_VER
#pragma comment(lib, "stdc++fs")
#endif

namespace fs = std::filesystem;
using namespace std;

const string vaultName = ".hidden_vault";

const string RESET  = "\033[0m";
const string GREEN  = "\033[1;32m";
const string DIM    = "\033[2;32m";
const string CLEAR  = "\033[2J\033[H";
const string HIDE_CURSOR = "\033[?25l";
const string SHOW_CURSOR = "\033[?25h";

// Default terminal size (works on both Linux and Windows)
const int DEFAULT_ROWS = 25;
const int DEFAULT_COLS = 80;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
atomic<bool> keepRain{true};
mutex coutMutex;

string randomChar()
{
    const string chars = "010101001101010010101011001010100101010100101010";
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

void drawMatrix(int cols, int rows)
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
        if (col.y > rows + col.length)
        {
            col.y = -col.length;
            col.x = rng() % cols;
            col.speed = 1 + rng() % 3;
            col.length = 5 + rng() % rows;
        }

        for (int i = 0; i < col.length; ++i)
        {
            int charY = col.y - i;
            if (charY < 0 || charY >= rows) continue;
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

void matrixRainThread(int cols, int rows)
{
    initColumns(cols, rows);
    while (keepRain.load())
    {
        drawMatrix(cols, rows);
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

void restoreFromVault(const fs::path &root, const fs::path &vaultFile, const fs::path &vaultRoot)
{
    fs::path rel = fs::relative(vaultFile, vaultRoot);
    string filename = rel.filename().string();

    if (filename.rfind(".", 0) == 0)
        filename = filename.substr(1);

    fs::path original = root / rel.parent_path() / filename;

    try
    {
        fs::create_directories(original.parent_path());
        fs::rename(vaultFile, original);
    }
    catch (const fs::filesystem_error &e)
    {
        cerr << "[!] Filesystem error: " << e.what() << "\n";
    }
    catch (const exception &e)
    {
        cerr << "[!] Error: " << e.what() << "\n";
    }

    cout << GREEN << "[+] RESTORED: " << RESET << original << "\n";
}

// Bell character works on both Linux and Windows terminals
void playSuccessBeep()
{
    cout << "\a\a\a" << flush;
}

int main()
{
    const int cols = DEFAULT_COLS;
    const int rows = DEFAULT_ROWS;

    cout << CLEAR << HIDE_CURSOR;

    fs::path root;
    try
    {
        root = fs::current_path();
    }
    catch (const fs::filesystem_error &e)
    {
        cerr << "[!] Cannot get current directory: " << e.what() << "\n";
        return 1;
    }

    fs::path vaultRoot = root / vaultName;

    // Start background Matrix rain filling screen
    thread rainThread(matrixRainThread, cols, rows);

    {
        lock_guard<mutex> lock(coutMutex);
        cout << "\033[" << (rows/2) << ";" << (cols/2 - 20) << "H";
        cout << GREEN << "ANTIVIRUS PURGE PROTOCOL v1.0" << RESET << "\n";
        cout << DIM << "SCANNING VAULT FOR HIDDEN NODES..." << RESET << flush;
    }
    this_thread::sleep_for(chrono::milliseconds(800));

    if (!fs::exists(vaultRoot))
    {
        keepRain.store(false);
        rainThread.join();
        cout << CLEAR << SHOW_CURSOR;
        typewriter("NO HIDDEN VAULT FOUND. NOTHING TO RESTORE.", 25);
        cout << GREEN << "[+] NODES RESTORED: 0" << RESET << "\n";
        return 0;
    }

    int restored = 0;
    vector<fs::path> dirsToRemove;

    try
    {
        for (const auto &entry : fs::recursive_directory_iterator(vaultRoot))
        {
            if (!entry.is_regular_file())
                continue;

            string filename = entry.path().filename().string();
            if (filename.rfind(".", 0) != 0)
                continue;

            restoreFromVault(root, entry.path(), vaultRoot);
            restored++;
            this_thread::sleep_for(chrono::milliseconds(80));
        }
    }
    catch (const fs::filesystem_error &e)
    {
        cerr << "[!] Filesystem error during scan: " << e.what() << "\n";
    }
    catch (const exception &e)
    {
        cerr << "[!] Error during scan: " << e.what() << "\n";
    }

    // Collect empty vault subdirectories first (don't remove during iteration)
    try
    {
        for (const auto &entry : fs::recursive_directory_iterator(vaultRoot, fs::directory_options::skip_permission_denied))
        {
            if (fs::is_directory(entry.status()) && fs::is_empty(entry.path()))
            {
                dirsToRemove.push_back(entry.path());
            }
        }
    }
    catch (const fs::filesystem_error &e)
    {
        cerr << "[!] Filesystem error during cleanup: " << e.what() << "\n";
    }

    // Remove empty directories in reverse order (deepest first)
    sort(dirsToRemove.begin(), dirsToRemove.end(), greater<fs::path>());
    for (const auto &dir : dirsToRemove)
    {
        try
        {
            fs::remove(dir);
        }
        catch (const fs::filesystem_error &e)
        {
            cerr << "[!] Cannot remove directory: " << e.what() << "\n";
        }
    }

    // Stop the rain
    keepRain.store(false);
    rainThread.join();

    cout << CLEAR << SHOW_CURSOR;
    typewriter("PURGE SEQUENCE COMPLETE", 50);
    cout << GREEN << "[+] NODES RESTORED: " << RESET << restored << "\n";
    playSuccessBeep();   // success sound
    cout << GREEN << "> SYSTEM INTEGRITY RESTORED." << RESET << "\n";

    return 0;
}

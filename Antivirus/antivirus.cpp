#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

using namespace std;

const string marker = "[SIMULATED_VIRUS_MARKER]";
const string backupExtension = ".bak";

// Return true when the marker has been found in the file.
bool containsMarker(const fs::path &file)
{
    ifstream input(file);
    string line;

    while (getline(input, line))
    {
        if (line.find(marker) != string::npos)
        {
            return true;
        }
    }

    return false;
}

// Copy the backup over the marked file, then remove the backup.
void restoreFile(const fs::path &file)
{
    fs::path backup = file;
    backup += backupExtension;

    ifstream saved(backup, ios::binary);
    ofstream original(file, ios::binary);
    original << saved.rdbuf();

    fs::remove(backup);

    cout << "Restored: " << file << "\n";
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        cout << "Usage: antivirus <folder>\n";
        return 1;
    }

    fs::path root = argv[1];

    if (!fs::exists(root) || !fs::is_directory(root))
    {
        cout << "That folder does not exist.\n";
        return 1;
    }

    cout << "Scanning folder: " << root << "\n\n";

    int cleaned = 0;
    int clean = 0;

    for (const auto &entry : fs::recursive_directory_iterator(root))
    {
        if (!entry.is_regular_file() || entry.path().extension() != ".txt")
        {
            continue;
        }

        if (containsMarker(entry.path()))
        {
            fs::path backup = entry.path();
            backup += backupExtension;

            if (fs::exists(backup))
            {
                restoreFile(entry.path());
                cleaned++;
            }
            else
            {
                cout << "Marked but no backup: " << entry.path() << "\n";
            }
        }
        else
        {
            clean++;
        }
    }

    cout << "\nFiles cleaned: " << cleaned << "\n";
    cout << "Files already clean: " << clean << "\n";

    return 0;
}

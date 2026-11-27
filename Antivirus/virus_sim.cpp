#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

using namespace std;

const string marker = "[SIMULATED_VIRUS_MARKER]";
const string backupExtension = ".bak";

// Return true when the marker has already been written into the file.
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

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        cout << "Usage: virus_sim <folder>\n";
        return 1;
    }

    fs::path root = argv[1];

    if (!fs::exists(root) || !fs::is_directory(root))
    {
        cout << "That folder does not exist.\n";
        return 1;
    }

    int alreadyMarked = 0;

    for (const auto &entry : fs::recursive_directory_iterator(root))
    {
        if (entry.is_regular_file() && entry.path().extension() == ".txt")
        {
            if (containsMarker(entry.path()))
            {
                alreadyMarked++;
            }
        }
    }

    cout << "Already marked: " << alreadyMarked << "\n";

    return 0;
}

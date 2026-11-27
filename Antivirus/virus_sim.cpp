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

// Save the original file, then append the marker to it.
void infectFile(const fs::path &file)
{
    fs::path backup = file;
    backup += backupExtension;

    ifstream original(file, ios::binary);
    ofstream saved(backup, ios::binary);
    saved << original.rdbuf();

    ofstream output(file, ios::app);
    output << marker << "\n";

    cout << "Infected: " << file << "\n";
    cout << "Backup:   " << backup << "\n";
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

    cout << "Simulating infection inside: " << root << "\n";
    cout << "Only .txt files in this folder tree are changed.\n\n";

    int infected = 0;
    int alreadyInfected = 0;

    for (const auto &entry : fs::recursive_directory_iterator(root))
    {
        if (entry.is_regular_file() && entry.path().extension() == ".txt")
        {
            if (containsMarker(entry.path()))
            {
                cout << "Already marked: " << entry.path() << "\n";
                alreadyInfected++;
            }
            else
            {
                infectFile(entry.path());
                infected++;
            }
        }
    }

    cout << "\nNew infections: " << infected << "\n";
    cout << "Already marked: " << alreadyInfected << "\n";

    return 0;
}

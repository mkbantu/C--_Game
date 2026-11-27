#include <filesystem>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

using namespace std;

const string marker = "[SIMULATED_VIRUS_MARKER]";
const string backupExtension = ".bak";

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

    int textFiles = 0;

    for (const auto &entry : fs::recursive_directory_iterator(root))
    {
        if (entry.is_regular_file() && entry.path().extension() == ".txt")
        {
            textFiles++;
        }
    }

    cout << "Scanning folder: " << root << "\n";
    cout << "Text files found: " << textFiles << "\n";

    return 0;
}

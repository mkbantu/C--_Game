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

    return 0;
}

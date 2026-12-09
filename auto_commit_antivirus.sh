#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")"

VIRUS="Antivirus/virus_sim.cpp"
ANTI="Antivirus/antivirus.cpp"

real_time=false
if [[ "${1:-}" == "--real-time" ]]; then
    real_time=true
fi

base=$(git log -1 --format=%ct)
gaps=(${FIB_GAPS:-1 1 2 3 5 8 13 21 34 55})

backup_dir=$(mktemp -d)
trap 'rm -rf "$backup_dir"' EXIT

cp "$VIRUS" "$backup_dir/virus.cpp"
cp "$ANTI" "$backup_dir/anti.cpp"

write_virus_1() {
    cat > "$VIRUS" <<'__VIRUS_1__'
#include <iostream>

using namespace std;

int main()
{
    return 0;
}
__VIRUS_1__
}

write_anti_1() {
    cat > "$ANTI" <<'__ANTI_1__'
#include <iostream>

using namespace std;

int main()
{
    return 0;
}
__ANTI_1__
}

write_virus_2() {
    cat > "$VIRUS" <<'__VIRUS_2__'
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
__VIRUS_2__
}

write_anti_2() {
    cat > "$ANTI" <<'__ANTI_2__'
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
__ANTI_2__
}

write_virus_3() {
    cat > "$VIRUS" <<'__VIRUS_3__'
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
__VIRUS_3__
}

write_anti_3() {
    cat > "$ANTI" <<'__ANTI_3__'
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

    int marked = 0;
    int clean = 0;

    for (const auto &entry : fs::recursive_directory_iterator(root))
    {
        if (!entry.is_regular_file() || entry.path().extension() != ".txt")
        {
            continue;
        }

        if (containsMarker(entry.path()))
        {
            cout << "Marked: " << entry.path() << "\n";
            marked++;
        }
        else
        {
            clean++;
        }
    }

    cout << "Marked files: " << marked << "\n";
    cout << "Clean files: " << clean << "\n";

    return 0;
}
__ANTI_3__
}

write_virus_4() {
    cat > "$VIRUS" <<'__VIRUS_4__'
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

    int infected = 0;
    int alreadyMarked = 0;

    for (const auto &entry : fs::recursive_directory_iterator(root))
    {
        if (entry.is_regular_file() && entry.path().extension() == ".txt")
        {
            if (containsMarker(entry.path()))
            {
                alreadyMarked++;
            }
            else
            {
                infectFile(entry.path());
                infected++;
            }
        }
    }

    cout << "New infections: " << infected << "\n";
    cout << "Already marked: " << alreadyMarked << "\n";

    return 0;
}
__VIRUS_4__
}

write_anti_4() {
    cat > "$ANTI" <<'__ANTI_4__'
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

    cout << "Files cleaned: " << cleaned << "\n";
    cout << "Files already clean: " << clean << "\n";

    return 0;
}
__ANTI_4__
}

write_virus_5() {
    cp "$backup_dir/virus.cpp" "$VIRUS"
}

write_anti_5() {
    cp "$backup_dir/anti.cpp" "$ANTI"
}

steps=(write_virus_1 write_anti_1 write_virus_2 write_anti_2 write_virus_3 write_anti_3 write_virus_4 write_anti_4 write_virus_5 write_anti_5)
files=("$VIRUS" "$ANTI" "$VIRUS" "$ANTI" "$VIRUS" "$ANTI" "$VIRUS" "$ANTI" "$VIRUS" "$ANTI")
messages=(
    "Start virus simulator with a minimal main function"
    "Start antivirus with a minimal main function"
    "Add folder validation to the virus simulator"
    "Add folder scanning to the antivirus"
    "Add marker detection to the virus simulator"
    "Add marker detection to the antivirus"
    "Add file infection with backups to the virus simulator"
    "Add file restoration to the antivirus"
    "Finish virus simulator with infection summary"
    "Finish antivirus with cleanup summary"
)

total_minutes=0

for i in "${!steps[@]}"; do
    if [[ "$real_time" == true ]]; then
        sleep $((gaps[i] * 60))
        stamp=$(date '+%Y-%m-%d %H:%M:%S %z')
    else
        total_minutes=$((total_minutes + gaps[i]))
        stamp=$(date -d "@$((base + total_minutes * 60))" '+%Y-%m-%d %H:%M:%S %z')
    fi

    "${steps[$i]}"
    g++ -std=c++17 -Wall -Wextra -fsyntax-only "${files[$i]}"

    git add -- "${files[$i]}"
    GIT_AUTHOR_DATE="$stamp" GIT_COMMITTER_DATE="$stamp" git commit -m "${messages[$i]}" >/dev/null

    echo "[$((i + 1))/${#steps[@]}] ${messages[$i]} -> $stamp"
done

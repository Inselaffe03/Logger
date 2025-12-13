#include "logreader.h"

#include <cstdint>
#include <fstream>
#include <iostream>
#include <unordered_map>
#include <vector>
#include <regex>
#include <string>
#include <map>
#include <cstdint>

#if defined(_WIN32)
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

// ANSI-Farbcodes
#define COLOR_RESET   "\033[0m"
#define COLOR_YELLOW  "\033[33m"
#define COLOR_GREEN   "\033[32m"
#define COLOR_WHITE   "\033[97m"

// Task-Farben (max. 6)
const std::vector<std::string> taskColors = {
    "\033[31m", // rot
    "\033[32m", // grün
    "\033[33m", // gelb
    "\033[34m", // blau
    "\033[35m", // magenta
    "\033[36m"  // cyan
};

// ----- plattformspezifische _getch() Funktion -----
int getch_nonblock() {
#if defined(_WIN32)
    return _getch();
#else
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
#endif
}

LogReader::LogReader(const std::string& filename)
    : filename(filename) {}

bool LogReader::printFile() const {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "\033[31m" // rot
                  << "Fehler: konnte Datei '" << filename << "' nicht oeffnen.\n"
                  << COLOR_RESET;
        return false;
    }

    std::unordered_map<uint64_t, std::string> messageMap;
    std::vector<std::string> logLines;
    std::map<uint64_t, std::string> taskColorMap; // Task-ID -> Farbe

    std::string line;
    bool parsingKeyValue = false;
    uint64_t currentKey = 0;

    // ---------- Datei einlesen ----------
    while (std::getline(file, line)) {
        if (line.find("#####") != std::string::npos) {
            parsingKeyValue = true;
            continue;
        }

        if (!parsingKeyValue) {
            logLines.push_back(line);
        } else {
            if (line.rfind("Key:", 0) == 0) {
                currentKey = std::stoull(line.substr(4));
            } else if (line.rfind("Value:", 0) == 0) {
                messageMap[currentKey] = line.substr(6);
            }
        }
    }

    // ---------- Message Keys ersetzen ----------
    std::regex messageRegex(R"(\[message:\s*(\d+)\])");
    std::regex internIdRegex(R"(\[ID (\d+)\])");
    int colorIndex = 0;

    for (std::string &logLine : logLines) {
        // Message ersetzen (optional)
        std::smatch match;
        if (std::regex_search(logLine, match, messageRegex)) {
            uint64_t key = std::stoull(match[1]);
            auto it = messageMap.find(key);
            if (it != messageMap.end()) {
                logLine = std::regex_replace(logLine, messageRegex, "[message: " + it->second + "]");
            } else {
                logLine = std::regex_replace(logLine, messageRegex, "[message: UNKNOWN KEY]");
            }
        }

        // Interne ID einfärben inklusive alles links davon
        if (std::regex_search(logLine, match, internIdRegex)) {
            uint64_t id = std::stoull(match[1]);
            if (taskColorMap.find(id) == taskColorMap.end() && colorIndex < 6) {
                taskColorMap[id] = taskColors[colorIndex++];
            }
            std::string color = taskColorMap.count(id) ? taskColorMap[id] : COLOR_RESET;

            size_t idPos = logLine.find(match[0].str());
            if (idPos != std::string::npos) {
                std::string coloredPart = logLine.substr(0, idPos + match[0].str().length());
                std::string restPart = logLine.substr(idPos + match[0].str().length());
                logLine = color + coloredPart + COLOR_RESET + restPart;
            }
        }
    }

    // ---------- Ausgabe Header ----------
    std::cout << COLOR_YELLOW
              << "===== Inhalt von '" << filename << "' =====\n\n"
              << COLOR_RESET;

    // ---------- Scrollen ----------
    size_t startLine = 0;
    const size_t windowHeight = 20;
    size_t lineNumber = 1;

    while (true) {
        system("cls||clear"); // Windows/Linux

        for (size_t i = 0; i < windowHeight && (startLine + i) < logLines.size(); ++i) {
            std::cout << COLOR_WHITE << (lineNumber + i) << ": " << COLOR_RESET
                      << logLines[startLine + i] << "\n";
        }

        std::cout << COLOR_GREEN
                  << "\nBenutze Pfeiltasten up/down zum Scrollen, C zum Beenden."
                  << COLOR_RESET << "\n";

        int ch = getch_nonblock();
#if defined(_WIN32)
        if (ch == 224) { // Pfeiltasten
            ch = getch_nonblock();
            if (ch == 72 && startLine > 0) startLine--;      // UP
            else if (ch == 80 && startLine + windowHeight < logLines.size()) startLine++; // DOWN
        } else if (ch == 'c' || ch == 'C') break;
#else
        if (ch == 27) { // ESC
            getchar();   // '['
            ch = getchar();
            if (ch == 'A' && startLine > 0) startLine--; // UP
            else if (ch == 'B' && startLine + windowHeight < logLines.size()) startLine++; // DOWN
        } else if (ch == 'c' || ch == 'C') break;
#endif
        lineNumber = startLine + 1;
    }

    std::cout << COLOR_GREEN
              << "===== Ende der Datei =====\n"
              << COLOR_RESET;

    return true;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "\033[31mFehler: Kein Log-Dateipfad angegeben.\n"
                  << "\033[0m";
        std::cerr << "Benutzung: " << argv[0] << " <logdatei>\n";
        return 1;
    }

    std::string logFilePath = argv[1];
    LogReader reader(logFilePath);

    if (!reader.printFile()) {
        return 1;
    }

    return 0;
}

#include "logreader.h"
#include <fstream>
#include <iostream>
#include <unordered_map>
#include <vector>
#include <regex>
#include <string>

#if defined(_WIN32)
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

// ANSI-Farbcodes
#define COLOR_RESET   "\033[0m"
#define COLOR_YELLOW  "\033[33m"
#define COLOR_BLUE    "\033[34m"
#define COLOR_GREEN   "\033[32m"
#define COLOR_RED     "\033[31m"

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
        std::cerr << COLOR_RED
                  << "Fehler: konnte Datei '" << filename << "' nicht oeffnen.\n"
                  << COLOR_RESET;
        return false;
    }

    std::unordered_map<uint64_t, std::string> messageMap;
    std::vector<std::string> logLines;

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
    for (std::string &logLine : logLines) {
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
    }

    // ---------- Ausgabe Header ----------
    std::cout << COLOR_YELLOW
              << "===== Inhalt von '" << filename << "' =====\n\n"
              << COLOR_RESET;

    // ---------- Scrollen ohne externe Bibliotheken ----------
    size_t startLine = 0;
    const size_t windowHeight = 20;
    size_t lineNumber = 1;

    while (true) {
        system("cls||clear"); // Windows/Linux

        for (size_t i = 0; i < windowHeight && (startLine + i) < logLines.size(); ++i) {
            std::cout << COLOR_BLUE << (lineNumber + i) << ": " << COLOR_RESET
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

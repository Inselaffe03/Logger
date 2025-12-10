#include "logreader.h"
#include <fstream>
#include <iostream>

// ANSI-Farbcodes
#define COLOR_RESET   "\033[0m"
#define COLOR_YELLOW  "\033[33m"
#define COLOR_BLUE    "\033[34m"
#define COLOR_GREEN   "\033[32m"
#define COLOR_RED     "\033[31m"

LogReader::LogReader(const std::string& filename)
    : filename(filename) {}

bool LogReader::printFile() const {
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << COLOR_RED << "Fehler: konnte Datei '"
                  << filename << "' nicht oeffnen.\n" << COLOR_RESET;
         return false;
    }

    std::cout << COLOR_YELLOW
              << "===== Inhalt von '" << filename << "' =====\n\n"
              << COLOR_RESET;

    std::string line;
    size_t lineNumber = 1;
    const size_t linesPerPage = 20;   // Anzahl Zeilen pro Seite
    size_t lineCountOnPage = 0;

    while (std::getline(file, line)) {

        // Zeilennummer farbig
        std::cout << COLOR_BLUE << lineNumber << ": "
                  << COLOR_RESET << line << "\n";

        ++lineNumber;
        ++lineCountOnPage;

        // Paging: nach 20 Zeilen pausieren
        if (lineCountOnPage >= linesPerPage) {
            std::cout << COLOR_GREEN
                      << "\n-- Weiter mit Enter --"
                      << COLOR_RESET;
            std::cin.get(); // auf Enter warten
            std::cout << "\n";
            lineCountOnPage = 0;
        }
    }

    std::cout << "\n" << COLOR_GREEN
              << "===== Ende der Datei =====\n"
              << COLOR_RESET;

    return true;
}

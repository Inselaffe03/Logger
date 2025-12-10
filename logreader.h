#ifndef LOGREADER_H
#define LOGREADER_H

#include <string>

class LogReader {
public:
    explicit LogReader(const std::string& filename);
    bool printFile() const;

private:
    std::string filename;
};

#endif // LOGREADER_H

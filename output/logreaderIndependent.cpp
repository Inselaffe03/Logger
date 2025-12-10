#include <iostream>
#include "logreader.h"

int main() {
    if (const LogReader reader("../log.txt"); !reader.printFile()) {
        return 1;
    }
    return 0;
}
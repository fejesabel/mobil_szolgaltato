
#include "utils.h"

String getLine(std::istream& is, char end) {
    String line;
    char c = is.get();
    while (c != end) {
        line = line + c;
        c = is.get();
    }
    return line;
}

Tarolo<String> split(String& characters, char delim) {
    Tarolo<String> result;
    String s;
    for (int i = 0; i < characters.size(); i++) {
        if (characters[i] == delim) {
            result.push_back(s);
            s = "";
        }
        else {
            s = s + characters[i];
        }
    }
    result.push_back(s);
    return result;
}
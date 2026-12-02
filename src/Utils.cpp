// Utils.cpp
#include "Utils.h"
#include <iostream>
#include <cctype>

using namespace std;

string trim(const string& s) {
    size_t start = 0;
    while (start < s.size() && isspace((unsigned char)s[start])) start++;
    size_t end = s.size();
    while (end > start && isspace((unsigned char)s[end - 1])) end--;
    return s.substr(start, end - start);
}

// Converts text to int. Returns false if the text is not a whole number.
bool toInt(const string& s, int& out) {
    string t = trim(s);
    if (t.empty()) return false;
    try {
        size_t pos = 0;
        int value = stoi(t, &pos);
        if (pos != t.size()) return false;   // extra characters like "12abc"
        out = value;
        return true;
    } catch (...) {
        return false;                        // not a number or too big
    }
}

bool readLine(const string& prompt, string& out) {
    cout << prompt;
    if (!getline(cin, out)) return false;
    out = trim(out);
    return true;
}

// Keeps asking until the user types a number between minValue and maxValue.
bool readInt(const string& prompt, int minValue, int maxValue, int& out) {
    string line;
    while (true) {
        if (!readLine(prompt, line)) return false;
        int value;
        if (toInt(line, value) && value >= minValue && value <= maxValue) {
            out = value;
            return true;
        }
        cout << "  Invalid input. Enter a number from " << minValue
             << " to " << maxValue << ".\n";
    }
}

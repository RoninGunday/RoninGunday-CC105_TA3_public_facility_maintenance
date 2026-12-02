// Utils.h - small helper functions for safe input
#ifndef UTILS_H
#define UTILS_H

#include <string>

std::string trim(const std::string& s);
bool toInt(const std::string& s, int& out);

// Both return false if the input stream is closed (EOF).
bool readLine(const std::string& prompt, std::string& out);
bool readInt(const std::string& prompt, int minValue, int maxValue, int& out);

#endif

#ifndef UTILITIES_H
#define UTILITIES_H

#include <vector>
#include <string>

std::vector<int> generateRandomInt(int n, int minVal, int maxVal);
std::vector<std::string> generateRandomString(int n, int maxLen);
std::vector<int> readIntFromFile(const std::string& filename);
std::vector<std::string> readStringFromFile(const std::string& filename);
std::vector<int> inputManualInt();
void exportComparisonTable(const std::string& filename, const std::vector<std::vector<std::string>>& table);
void printTable(const std::vector<std::vector<std::string>>& table);

#endif
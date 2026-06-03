#ifndef SEARCHING_H
#define SEARCHING_H

#include <vector>
#include <string>
#include <unordered_map>
#include <chrono>

struct SearchResult {
    int index;           // -1 jika tidak ditemukan
    long long steps;
    double timeMs;
};

// Hash-based Search untuk integer (menggunakan std::unordered_map)
SearchResult hashSearchInt(const std::vector<int>& arr, int target);

// Hash-based Search untuk string
SearchResult hashSearchString(const std::vector<std::string>& arr, const std::string& target);

#endif
#include "searching.h"
#include <unordered_map>
#include <iostream>

using namespace std;

// ---------- HASH SEARCH INTEGER ----------
SearchResult hashSearchInt(const vector<int>& arr, int target) {
    auto start = chrono::high_resolution_clock::now();
    unordered_map<int, int> hashMap;
    long long steps = 0;

    // Build hash table (nilai -> indeks terakhir)
    for (size_t i = 0; i < arr.size(); i++) {
        hashMap[arr[i]] = i;
        steps++;
    }

    // Pencarian
    steps++;
    auto it = hashMap.find(target);
    int index = (it != hashMap.end()) ? it->second : -1;

    auto end = chrono::high_resolution_clock::now();
    double timeMs = chrono::duration<double, milli>(end - start).count();
    return {index, steps, timeMs};
}

// ---------- HASH SEARCH STRING ----------
SearchResult hashSearchString(const vector<string>& arr, const string& target) {
    auto start = chrono::high_resolution_clock::now();
    unordered_map<string, int> hashMap;
    long long steps = 0;

    for (size_t i = 0; i < arr.size(); i++) {
        hashMap[arr[i]] = i;
        steps++;
    }

    steps++;
    auto it = hashMap.find(target);
    int index = (it != hashMap.end()) ? it->second : -1;

    auto end = chrono::high_resolution_clock::now();
    double timeMs = chrono::duration<double, milli>(end - start).count();
    return {index, steps, timeMs};
}
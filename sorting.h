#ifndef SORTING_H
#define SORTING_H

#include <vector>
#include <string>
#include <chrono>

struct SortResult {
    std::vector<int> sortedArray;
    double timeMs;
    long long comparisons;
    long long swaps;
};

// Bucket Sort untuk integer
SortResult bucketSortInt(std::vector<int> arr, bool verbose = false);

// Bucket Sort untuk string (berdasarkan panjang atau leksikografis)
SortResult bucketSortString(std::vector<std::string> arr, bool verbose = false);

// Bubble Sort untuk perbandingan (integer)
SortResult bubbleSortInt(std::vector<int> arr, bool verbose = false);

#endif
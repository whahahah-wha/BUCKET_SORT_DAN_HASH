#include "sorting.h"
#include <algorithm>
#include <iostream>
#include <cmath>
#include <vector>

using namespace std;

// ---------- BUCKET SORT UNTUK INTEGER ----------
SortResult bucketSortInt(vector<int> arr, bool verbose) {
    auto start = chrono::high_resolution_clock::now();
    long long comps = 0, swaps = 0;
    int n = arr.size();
    if (n == 0) return {arr, 0, 0, 0};

    // Cari min dan max
    int minVal = arr[0], maxVal = arr[0];
    for (int i = 1; i < n; i++) {
        comps++;
        if (arr[i] < minVal) minVal = arr[i];
        if (arr[i] > maxVal) maxVal = arr[i];
    }

    // Jumlah bucket = akar(n) atau n/10
    int numBuckets = max(1, (int)sqrt(n));
    vector<vector<int>> buckets(numBuckets);

    // Memasukkan elemen ke bucket
    double range = (maxVal - minVal + 1) / (double)numBuckets;
    for (int i = 0; i < n; i++) {
        int idx = (int)((arr[i] - minVal) / range);
        if (idx >= numBuckets) idx = numBuckets - 1;
        buckets[idx].push_back(arr[i]);
        comps++;
    }

    // Urutkan setiap bucket (pakai insertion sort - stabil)
    for (int i = 0; i < numBuckets; i++) {
        for (size_t j = 1; j < buckets[i].size(); j++) {
            int key = buckets[i][j];
            int k = (int)j - 1;
            while (k >= 0 && buckets[i][k] > key) {
                comps++;
                buckets[i][k+1] = buckets[i][k];
                swaps++;
                k--;
            }
            comps++;
            buckets[i][k+1] = key;
            swaps++;
        }
    }

    // Gabungkan semua bucket
    vector<int> result;
    for (int i = 0; i < numBuckets; i++) {
        result.insert(result.end(), buckets[i].begin(), buckets[i].end());
    }

    // Trace jika diperlukan
    if (verbose && n <= 20) {
        cout << "\n[Trace Bucket Sort - Integer]\n";
        cout << "Min = " << minVal << ", Max = " << maxVal << ", Jumlah bucket = " << numBuckets << "\n";
        for (int i = 0; i < numBuckets; i++) {
            cout << "Bucket " << i << ": ";
            for (int v : buckets[i]) cout << v << " ";
            cout << endl;
        }
        cout << "Hasil akhir: ";
        for (int v : result) cout << v << " ";
        cout << endl;
    }

    auto end = chrono::high_resolution_clock::now();
    double timeMs = chrono::duration<double, milli>(end - start).count();
    return {result, timeMs, comps, swaps};
}

// ---------- BUBBLE SORT UNTUK PERBANDINGAN ----------
SortResult bubbleSortInt(vector<int> arr, bool verbose) {
    auto start = chrono::high_resolution_clock::now();
    long long comps = 0, swaps = 0;
    int n = arr.size();
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            comps++;
            if (arr[j] > arr[j+1]) {
                swap(arr[j], arr[j+1]);
                swaps++;
            }
        }
    }
    if (verbose && n <= 20) {
        cout << "\n[Trace Bubble Sort]: ";
        for (int v : arr) cout << v << " ";
        cout << endl;
    }
    auto end = chrono::high_resolution_clock::now();
    double timeMs = chrono::duration<double, milli>(end - start).count();
    return {arr, timeMs, comps, swaps};
}

// ---------- BUCKET SORT UNTUK STRING (berdasarkan panjang) ----------
SortResult bucketSortString(vector<string> arr, bool verbose) {
    auto start = chrono::high_resolution_clock::now();
    long long comps = 0, swaps = 0;
    int n = arr.size();
    if (n == 0) return {vector<int>(), 0, 0, 0};

    // Cari panjang min dan max
    int minLen = arr[0].length(), maxLen = arr[0].length();
    for (int i = 1; i < n; i++) {
        comps++;
        int len = arr[i].length();
        if (len < minLen) minLen = len;
        if (len > maxLen) maxLen = len;
    }

    int numBuckets = max(1, maxLen - minLen + 1);
    vector<vector<string>> buckets(numBuckets);

    // Masukkan ke bucket berdasarkan panjang
    for (int i = 0; i < n; i++) {
        int idx = arr[i].length() - minLen;
        buckets[idx].push_back(arr[i]);
        comps++;
    }

    // Urutkan setiap bucket dengan insertion sort (leksikografis)
    for (int i = 0; i < numBuckets; i++) {
        for (size_t j = 1; j < buckets[i].size(); j++) {
            string key = buckets[i][j];
            int k = (int)j - 1;
            while (k >= 0 && buckets[i][k] > key) {
                comps++;
                buckets[i][k+1] = buckets[i][k];
                swaps++;
                k--;
            }
            comps++;
            buckets[i][k+1] = key;
            swaps++;
        }
    }

    vector<string> result;
    for (int i = 0; i < numBuckets; i++) {
        result.insert(result.end(), buckets[i].begin(), buckets[i].end());
    }

    if (verbose && n <= 20) {
        cout << "\n[Trace Bucket Sort - String]\n";
        for (int i = 0; i < numBuckets; i++) {
            cout << "Bucket panjang " << (minLen + i) << ": ";
            for (string s : buckets[i]) cout << s << " ";
            cout << endl;
        }
    }

    auto end = chrono::high_resolution_clock::now();
    double timeMs = chrono::duration<double, milli>(end - start).count();
    // Return empty vector<int> karena tipe tidak cocok, kita handle di main
    return {vector<int>(), timeMs, comps, swaps};
}
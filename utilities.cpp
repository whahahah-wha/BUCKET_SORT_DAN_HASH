#include "utilities.h"
#include <iostream>
#include <fstream>
#include <random>
#include <iomanip>
#include <sstream>

using namespace std;

vector<int> generateRandomInt(int n, int minVal, int maxVal) {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dist(minVal, maxVal);
    vector<int> result(n);
    for (int i = 0; i < n; i++) result[i] = dist(gen);
    return result;
}

vector<string> generateRandomString(int n, int maxLen) {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> lenDist(1, maxLen);
    uniform_int_distribution<int> charDist(97, 122); // a-z
    vector<string> result;
    for (int i = 0; i < n; i++) {
        int len = lenDist(gen);
        string s;
        for (int j = 0; j < len; j++) s += (char)charDist(gen);
        result.push_back(s);
    }
    return result;
}

vector<int> readIntFromFile(const string& filename) {
    ifstream file(filename);
    vector<int> data;
    int val;
    while (file >> val) data.push_back(val);
    return data;
}

vector<string> readStringFromFile(const string& filename) {
    ifstream file(filename);
    vector<string> data;
    string word;
    while (file >> word) data.push_back(word);
    return data;
}

vector<int> inputManualInt() {
    int n;
    cout << "Masukkan jumlah data (max 100): ";
    cin >> n;
    if (n > 100) n = 100;
    vector<int> data(n);
    cout << "Masukkan " << n << " bilangan bulat: ";
    for (int i = 0; i < n; i++) cin >> data[i];
    return data;
}

void exportComparisonTable(const string& filename, const vector<vector<string>>& table) {
    ofstream file(filename);
    for (const auto& row : table) {
        for (size_t i = 0; i < row.size(); i++) {
            file << row[i];
            if (i != row.size()-1) file << ",";
        }
        file << "\n";
    }
    cout << "Tabel berhasil diekspor ke " << filename << endl;
}

void printTable(const vector<vector<string>>& table) {
    for (const auto& row : table) {
        for (const auto& cell : row) {
            cout << setw(20) << left << cell;
        }
        cout << endl;
    }
}
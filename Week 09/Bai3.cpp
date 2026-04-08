#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <unordered_map>
#include <algorithm>

using namespace std;

string toLower(const string& s) {
    string r = s;
    for (char& c : r) c = tolower(c);
    return r;
}

bool processFreq(const string& inPath, const string& outPath) {
    ifstream in(inPath);
    if (!in.is_open()) return false;
    
    unordered_map<string, int> freq;
    string word;
    while (in >> word) {
        freq[toLower(word)]++;
    }
    in.close();

    vector<pair<string, int>> vec(freq.begin(), freq.end());
    sort(vec.begin(), vec.end(), [](const pair<string, int>& a, const pair<string, int>& b) {
        if (a.second != b.second) return a.second > b.second;
        return a.first < b.first;
    });

    ofstream out(outPath);
    if (!out.is_open()) return false;
    out << "word,freq\n";
    for (const auto& p : vec) out << p.first << "," << p.second << "\n";
    out.close();
    return true;
}

int main() {
    if (!processFreq("data/text_b3.txt", "output/freq_b3.csv")) return 1;
    return 0;
}

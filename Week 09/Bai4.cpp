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

int main() {
    ifstream conf("data/config_b4.txt");
    int K = 1; 
    if (conf.is_open()) { conf >> K; conf.close(); }

    ifstream in("data/text_b4.txt");
    if (!in.is_open()) return 1;
    unordered_map<string, int> freq;
    string word;
    while (in >> word) freq[toLower(word)]++;
    in.close();

    vector<pair<string, int>> vec(freq.begin(), freq.end());
    sort(vec.begin(), vec.end(), [](const pair<string, int>& a, const pair<string, int>& b) {
        if (a.second != b.second) return a.second > b.second;
        return a.first < b.first;
    });

    ofstream out("output/topk_b4.csv");
    if (!out.is_open()) return 1;
    out << "word,freq\n";
    for (int i = 0; i < min(K, (int)vec.size()); ++i) {
        out << vec[i].first << "," << vec[i].second << "\n";
    }
    out.close();
    return 0;
}

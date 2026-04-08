#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <unordered_set>
#include <unordered_map>
#include <algorithm>
#include <iomanip>

using namespace std;

string readText(const string& path) {
    ifstream in(path);
    if (!in.is_open()) return "";
    stringstream buffer; buffer << in.rdbuf();
    return buffer.str();
}

string normalize(const string& text) {
    string norm;
    for (char c : text) {
        if (isalpha(c)) norm += tolower(c);
        else norm += ' ';
    }
    return norm;
}

void tokenize(const string& text, vector<string>& tokens) {
    stringstream ss(text); string w;
    while (ss >> w) tokens.push_back(w);
}

void filterStopWords(vector<string>& tokens, const string& swPath) {
    ifstream in(swPath);
    unordered_set<string> sw;
    string w; while (in >> w) sw.insert(w);
    in.close();
    
    vector<string> filtered;
    for (const string& t : tokens) {
        if (sw.find(t) == sw.end()) filtered.push_back(t);
    }
    tokens = filtered;
}

void countFreq(const vector<string>& tokens, vector<pair<string, int>>& sorted_freq) {
    unordered_map<string, int> freq;
    for (const string& t : tokens) freq[t]++;
    for (const auto& p : freq) sorted_freq.push_back(p);
    sort(sorted_freq.begin(), sorted_freq.end(), [](const pair<string, int>& a, const pair<string, int>& b){
        if (a.second != b.second) return a.second > b.second;
        return a.first < b.first;
    });
}

void writeFreq(const string& path, const vector<pair<string, int>>& freq) {
    ofstream out(path); if (!out.is_open()) return;
    out << "word,freq\n";
    for (int i=0; i<min(20, (int)freq.size()); ++i) out << freq[i].first << "," << freq[i].second << "\n";
    out.close();
}

void writeSummary(const string& path, const vector<pair<string, int>>& freq, int total_tokens) {
    ofstream out(path); if (!out.is_open()) return;
    out << "total_tokens=" << total_tokens << "\nunique_tokens=" << freq.size() << "\n\nTop 5:\n";
    for (int i=0; i<min(5, (int)freq.size()); ++i) {
        out << left << setw(15) << freq[i].first << freq[i].second << "\n";
    }
    out.close();
}

int main() {
    string text = readText("data/text_b5.txt");
    string norm = normalize(text);
    vector<string> tokens;
    tokenize(norm, tokens);
    filterStopWords(tokens, "data/stopwords_b5.txt");
    int total_tokens = tokens.size();
    
    vector<pair<string, int>> freq;
    countFreq(tokens, freq);
    writeFreq("output/freq_b5.csv", freq);
    writeSummary("output/summary_b5.txt", freq, total_tokens);
    return 0;
}

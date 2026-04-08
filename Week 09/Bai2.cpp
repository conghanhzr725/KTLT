#include <iostream>
#include <fstream>
#include <string>
#include <sstream>

using namespace std;

string normalize(const string& s) {
    stringstream ss(s);
    string word;
    string res = "";
    bool first = true;
    while (ss >> word) {
        if (!first) res += " ";
        res += word;
        first = false;
    }
    return res;
}

bool processNormalize(const string& inPath, const string& outPath) {
    ifstream in(inPath);
    if (!in.is_open()) { cerr << "Không mở được input\n"; return false; }
    ofstream out(outPath);
    if (!out.is_open()) { cerr << "Không mở được output\n"; return false; }
    
    string line;
    while (getline(in, line)) {
        string norm = normalize(line);
        if (!norm.empty()) out << norm << "\n";
    }
    in.close(); out.close();
    return true;
}

int main() {
    if (!processNormalize("data/text_b2.txt", "output/normalized_b2.txt")) return 1;
    return 0;
}

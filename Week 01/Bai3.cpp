#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (string::npos == first) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}
bool isMissingToken(string t) {
    t = trim(t);
    if (t.empty()) return true;
    
    string lower_t = t;
    transform(lower_t.begin(), lower_t.end(), lower_t.begin(), ::tolower);
    
    if (lower_t == "na" || lower_t == "nan" || lower_t == "n/a") {
        return true;
    }
    return false;
}

int main() {
    string inputPath = "data/data_b3.csv";
    ifstream inFile(inputPath);
    if (!inFile.is_open()) {
        cerr << "Error: Cannot open file " << inputPath << endl;
        return 1;
    }
    
    string line;
    int lineIndex = 0; // 0-based index
    cout << "Kiem tra nhung dong missing tu " << inputPath << ":" << endl;
    while (getline(inFile, line)) {
        if (isMissingToken(line)) {
            cout << "Dong bi missing: " << lineIndex << "\n";
        }
        lineIndex++;
    }
    
    inFile.close();
    return 0;
}

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>

using namespace std;

string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (string::npos == first) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

vector<string> splitCSV(const string& line) {
    vector<string> result;
    if (line.empty()) {
        result.push_back("");
        return result;
    }
    stringstream ss(line);
    string token;
    while (getline(ss, token, ',')) {
        result.push_back(trim(token));
    }
    if (!line.empty() && line.back() == ',') {
        result.push_back("");
    }
    return result;
}

bool isNumber(const string& s) {
    if (s.empty()) return false;
    try {
        stod(s);
        return true;
    } catch (...) {
        return false;
    }
}

int main() {
    string inputPath = "data/data_b7.csv"; 
    ifstream inFile(inputPath);
    if (!inFile.is_open()) {
        cerr << "Error: Cannot open file " << inputPath << endl;
        return 1;
    }
    
    cout << "Kiem tra file " << inputPath << ":" << endl;
    string line;
    if (getline(inFile, line)) {
        vector<string> cells = splitCSV(line);
        if (cells.empty()) {
            cout << "has_header=0\n";
            return 0;
        }
        
        bool all_not_number = true;
        for (const string& c : cells) {
            if (isNumber(c)) {
                all_not_number = false;
                break;
            }
        }
        
        if (all_not_number) {
            cout << "has_header=1\nCols: ";
            for (size_t i = 0; i < cells.size(); ++i) {
                cout << "'" << cells[i] << "'";
                if (i < cells.size() - 1) cout << ", ";
            }
            cout << "\n";
        } else {
            cout << "has_header=0\n";
        }
    } else {
        cout << "File rong.\n";
    }
    
    inFile.close();
    return 0;
}

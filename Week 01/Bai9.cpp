#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <unordered_map>
#include <unordered_set>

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

int main() {
    string fileAPath = "data/fileA_b9.csv";
    string fileBPath = "data/fileB_b9.csv";
    string outputPath = "output/merged_b9.csv";
    
    unordered_map<string, double> dictA;
    unordered_map<string, double> dictB;
    unordered_set<string> all_ids;
    
    ifstream inFileA(fileAPath);
    if (!inFileA.is_open()) {
        cerr << "Error: Cannot open " << fileAPath << endl;
        return 1;
    }
    string line;
    bool first_A = true;
    while (getline(inFileA, line)) {
        vector<string> cells = splitCSV(line);
        if (cells.size() >= 2) {
            if (first_A && (cells[0] == "id" || isalpha(cells[0][0]))) {
                first_A = false;
                continue;
            }
            first_A = false;
            try {
                double val = stod(cells[1]);
                dictA[cells[0]] = val;
                all_ids.insert(cells[0]);
            } catch(...) {}
        }
    }
    inFileA.close();
    
    ifstream inFileB(fileBPath);
    if (!inFileB.is_open()) {
        cerr << "Error: Cannot open " << fileBPath << endl;
        return 1;
    }
    bool first_B = true;
    while (getline(inFileB, line)) {
        vector<string> cells = splitCSV(line);
        if (cells.size() >= 2) {
            if (first_B && (cells[0] == "id" || isalpha(cells[0][0]))) {
                first_B = false;
                continue;
            }
            first_B = false;
            try {
                double val = stod(cells[1]);
                dictB[cells[0]] = val;
                all_ids.insert(cells[0]);
            } catch(...) {}
        }
    }
    inFileB.close();
    
    ofstream outFile(outputPath);
    if (!outFile.is_open()) {
        cerr << "Error: Cannot open output " << outputPath << endl;
        return 1;
    }
    
    outFile << "id,score_A,score_B,diff\n";
    
    int joined_count = 0;
    int single_file_count = 0;
    
    for (const string& id : all_ids) {
        bool inA = dictA.count(id) > 0;
        bool inB = dictB.count(id) > 0;
        
        if (inA && inB) {
            double a = dictA[id];
            double b = dictB[id];
            outFile << id << "," << a << "," << b << "," << (a - b) << "\n";
            joined_count++;
        } else {
            single_file_count++;
        }
    }
    outFile.close();
    
    cout << "joined=" << joined_count << " / single_file_only=" << single_file_count << "\n";
    cout << "Da Merge. Ket qua tai " << outputPath << "\n";
    
    return 0;
}

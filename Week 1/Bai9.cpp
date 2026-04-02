#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <unordered_map>
#include <unordered_set>

using namespace std;

// Loại bỏ khoảng trắng, \t, \r, \n ở hai đầu chuỗi
string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, last - first + 1);
}

// Tách một dòng CSV thành các trường
vector<string> splitCSV(const string& line) {
    vector<string> result;
    if (line.empty()) { result.push_back(""); return result; }
    stringstream ss(line);
    string token;
    while (getline(ss, token, ',')) {
        result.push_back(trim(token));
    }
    if (line.back() == ',') result.push_back("");
    return result;
}

// Đọc file CSV 2 cột (id, value) vào map; bỏ qua header nếu có
bool readScoreFile(const string& path,
                   unordered_map<string, double>& dict,
                   unordered_set<string>& allIds) {
    ifstream inFile(path);
    if (!inFile.is_open()) {
        cerr << "Error: Cannot open " << path << endl;
        return false;
    }
    string line;
    bool firstRow = true;
    while (getline(inFile, line)) {
        vector<string> cells = splitCSV(line);
        if (cells.size() < 2) continue;
        if (firstRow) {
            firstRow = false;
            if (!cells[0].empty() && isalpha(cells[0][0])) continue; // header
        }
        try {
            dict[cells[0]] = stod(cells[1]);
            allIds.insert(cells[0]);
        } catch (...) {}
    }
    inFile.close();
    return true;
}

// Merge hai map theo id, ghi ra file kết quả
bool writeMerged(const string& path,
                 const unordered_map<string, double>& dictA,
                 const unordered_map<string, double>& dictB,
                 const unordered_set<string>& allIds,
                 int& joinedCount, int& singleCount) {
    ofstream outFile(path);
    if (!outFile.is_open()) {
        cerr << "Error: Cannot open output " << path << endl;
        return false;
    }
    outFile << "id,score_A,score_B,diff\n";
    joinedCount = 0;
    singleCount = 0;
    for (const string& id : allIds) {
        bool inA = dictA.count(id) > 0;
        bool inB = dictB.count(id) > 0;
        if (inA && inB) {
            double a = dictA.at(id);
            double b = dictB.at(id);
            outFile << id << "," << a << "," << b << "," << (a - b) << "\n";
            joinedCount++;
        } else {
            singleCount++;
        }
    }
    outFile.close();
    return true;
}

int main() {
    const string fileAPath  = "data/fileA_b9.csv";
    const string fileBPath  = "data/fileB_b9.csv";
    const string outputPath = "output/merged_b9.csv";

    unordered_map<string, double> dictA, dictB;
    unordered_set<string> allIds;

    if (!readScoreFile(fileAPath, dictA, allIds)) return 1;
    if (!readScoreFile(fileBPath, dictB, allIds)) return 1;

    int joinedCount = 0, singleCount = 0;
    if (!writeMerged(outputPath, dictA, dictB, allIds, joinedCount, singleCount)) return 1;

    cout << "joined=" << joinedCount << " / single_file_only=" << singleCount << "\n";
    cout << "Da Merge. Ket qua tai " << outputPath << "\n";
    return 0;
}

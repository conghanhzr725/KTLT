#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>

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

// Kiểm tra token có phải giá trị missing không
bool isMissingToken(string t) {
    t = trim(t);
    if (t.empty()) return true;
    string lower = t;
    transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    return (lower == "na" || lower == "nan" || lower == "n/a");
}

// Đọc ngưỡng lo / hi từ file config (mỗi dòng một giá trị)
bool readConfig(const string& path, double& lo, double& hi) {
    ifstream cfg(path);
    if (!cfg.is_open()) {
        cerr << "Error: Cannot open config file " << path << endl;
        return false;
    }
    string line;
    if (getline(cfg, line)) lo = stod(trim(line));
    if (getline(cfg, line)) hi = stod(trim(line));
    cfg.close();
    return true;
}

// Lọc dữ liệu trong khoảng [lo, hi], ghi ra file kết quả
bool filterData(const string& inPath, const string& outPath,
                double lo, double hi, int& kept, int& dropped) {
    ifstream inFile(inPath);
    if (!inFile.is_open()) {
        cerr << "Error: Cannot open data file " << inPath << endl;
        return false;
    }
    ofstream outFile(outPath);
    if (!outFile.is_open()) {
        cerr << "Error: Cannot open output file " << outPath << endl;
        return false;
    }
    kept = 0; dropped = 0;
    bool firstRow = true;
    string line;
    while (getline(inFile, line)) {
        vector<string> cells = splitCSV(line);
        if (cells.size() < 2) continue;
        if (firstRow) {
            firstRow = false;
            if (!cells[0].empty() && isalpha(cells[0][0])) {
                outFile << cells[0] << "," << cells[1] << "\n";
                continue;
            }
        }
        if (isMissingToken(cells[1])) { dropped++; continue; }
        try {
            double v = stod(cells[1]);
            if (v >= lo && v <= hi) { outFile << line << "\n"; kept++; }
            else                    { dropped++; }
        } catch (...) { dropped++; }
    }
    outFile << "kept=" << kept << " / dropped=" << dropped << "\n";
    inFile.close();
    outFile.close();
    return true;
}

int main() {
    const string configPath = "data/config_b8.txt";
    const string inputPath  = "data/data_b8.csv";
    const string outputPath = "output/filtered_b8.csv";

    double lo = 0, hi = 0;
    if (!readConfig(configPath, lo, hi)) return 1;

    int kept = 0, dropped = 0;
    if (!filterData(inputPath, outputPath, lo, hi, kept, dropped)) return 1;

    cout << "Da loc du lieu Bai 8. Ket qua trong " << outputPath << endl;
    return 0;
}

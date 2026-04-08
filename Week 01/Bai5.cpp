#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <iomanip>
using namespace std;
struct Record {
    string id;
    double math;
    double lit;
    double sci;
    bool math_missing;
    bool lit_missing;
    bool sci_missing;
    double total;
    string rank;
};
struct Summary {
    int gioi = 0;
    int kha = 0;
    int tb = 0;
    int yeu = 0;
};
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
    return (lower_t == "na" || lower_t == "nan" || lower_t == "n/a");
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
Record parseRow(const vector<string>& cells) {
    Record rec;
    rec.id = (cells.size() > 0 && !cells[0].empty()) ? cells[0] : "UNKNOWN";
    
    // Parse math
    if (cells.size() > 1 && !isMissingToken(cells[1])) {
        rec.math = stod(cells[1]);
        rec.math_missing = false;
    } else {
        rec.math = 0;
        rec.math_missing = true;
    }
    
    // Parse lit
    if (cells.size() > 2 && !isMissingToken(cells[2])) {
        rec.lit = stod(cells[2]);
        rec.lit_missing = false;
    } else {
        rec.lit = 0;
        rec.lit_missing = true;
    }
    
    // Parse sci
    if (cells.size() > 3 && !isMissingToken(cells[3])) {
        rec.sci = stod(cells[3]);
        rec.sci_missing = false;
    } else {
        rec.sci = 0;
        rec.sci_missing = true;
    }
    
    rec.total = rec.math + rec.lit + rec.sci;
    return rec;
}
string computeRank(double total) {
    if (total >= 24) return "Giỏi";
    if (total >= 18) return "Khá";
    if (total >= 12) return "Trung bình";
    return "Yếu";
}
bool writeResult(const string& path, const vector<Record>& records) {
    ofstream outFile(path);
    if (!outFile.is_open()) {
        cerr << "Error: Cannot open output file " << path << endl;
        return false;
    }
    
    outFile << "id,total,rank\n";
    Summary sum;
    for (const auto& rec : records) {
        outFile << rec.id << "," << fixed << setprecision(2) << rec.total << "," << rec.rank << "\n";
        
        // Count for summary
        if (rec.rank == "Giỏi") {
            sum.gioi++;
        } else if (rec.rank == "Khá") {
            sum.kha++;
        } else if (rec.rank == "Trung bình") {
            sum.tb++;
        } else {
            sum.yeu++;
        }
    }
    
    outFile << "Summary: Gioi=" << sum.gioi << ", Kha=" << sum.kha << ", TB=" << sum.tb << ", Yeu=" << sum.yeu << "\n";
    outFile.close();
    return true;
}
int main() {
    string inputPath = "data/scores_b5.csv";
    string outputPath = "output/result_b5.csv";
    
    ifstream inFile(inputPath);
    if (!inFile.is_open()) {
        cerr << "Error: Cannot open file " << inputPath << endl;
        return 1;
    }
    
    string line;
    vector<Record> records;
    
    // Read header and skip if exist
    bool first_row = true;
    while (getline(inFile, line)) {
        vector<string> cells = splitCSV(line);
        if (cells.empty()) continue;
        
        if (first_row) {
            first_row = false;
            if (cells.size() > 0 && cells[0] == "id") {
                continue; // Skip header
            }
        }
        
        Record rec = parseRow(cells);
        rec.rank = computeRank(rec.total);
        records.push_back(rec);
    }
    inFile.close();
    
    if (!writeResult(outputPath, records)) {
        return 1;
    }
    
    cout << "Da xu ly danh sach diem. Ket qua luu tai " << outputPath << endl;
    return 0;
}
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (string::npos == first) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

bool isMissing(string t) {
    t = trim(t);
    if (t.empty()) return true;
    string lower_t = t;
    transform(lower_t.begin(), lower_t.end(), lower_t.begin(), ::tolower);
    return (lower_t == "na" || lower_t == "nan" || lower_t == "n/a");
}

bool readCSVRaw(const string& path, vector<string>& raw) {
    ifstream in(path);
    if (!in.is_open()) { cerr << "Không thể mở file\n"; return false; }
    string line;
    while(getline(in, line)) {
        raw.push_back(trim(line));
    }
    in.close();
    return true;
}

void extractValidStats(const vector<string>& raw, vector<double>& valid, int& missingCount, double& median) {
    missingCount = 0;
    for (const string& s : raw) {
        if (isMissing(s)) missingCount++;
        else valid.push_back(stod(s));
    }
    
    median = 0;
    if (!valid.empty()) {
        vector<double> sortedCache = valid;
        sort(sortedCache.begin(), sortedCache.end());
        int m = sortedCache.size();
        if (m % 2 != 0) median = sortedCache[m / 2];
        else median = (sortedCache[m / 2 - 1] + sortedCache[m / 2]) / 2.0;
    }
}

bool writeImputedData(const string& outPath, const vector<string>& raw, double median) {
    ofstream out(outPath);
    if (!out.is_open()) { cerr << "Không thể mở file output\n"; return false; }
    out << "i,value_imputed\n";
    for (int i = 0; i < (int)raw.size(); ++i) {
        if (isMissing(raw[i])) {
            out << i << "," << median << "\n";
        } else {
            out << i << "," << stod(raw[i]) << "\n";
        }
    }
    out.close();
    return true;
}

bool writeSummary(const string& sumPath, int count_valid, int missing, double median) {
    ofstream sum(sumPath);
    if (!sum.is_open()) { cerr << "Không thể mở file summary output\n"; return false; }
    sum << "count_valid=" << count_valid << " / count_missing=" << missing << " / median=" << median << "\n";
    sum.close();
    return true;
}

int main() {
    vector<string> raw;
    if (!readCSVRaw("data/arrayMissing_b8.csv", raw)) return 1;
    
    vector<double> valid;
    int missing = 0;
    double median = 0;
    extractValidStats(raw, valid, missing, median);
    
    if (!writeImputedData("output/output_b8.csv", raw, median)) return 1;
    if (!writeSummary("output/summary_b8.txt", valid.size(), missing, median)) return 1;
    
    return 0;
}

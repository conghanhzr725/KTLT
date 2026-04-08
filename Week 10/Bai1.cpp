#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <cmath>
#include <iomanip>

using namespace std;

struct Record {
    string id;
    double val;
    bool is_missing;
    double zscore;
};

void parseCSV(const string& path, vector<Record>& records) {
    ifstream in(path);
    if (!in.is_open()) return;
    string line;
    if (getline(in, line)) {}
    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string id, val_s;
        if (getline(ss, id, ',') && getline(ss, val_s)) {
            Record r; r.id = id;
            if (val_s == "NA" || val_s == "NaN" || val_s.empty() || val_s == "N/A" || val_s == "nan") {
                r.is_missing = true; r.val = 0.0;
            } else {
                try { r.val = stod(val_s); r.is_missing = false; }
                catch (...) { r.is_missing = true; r.val = 0.0; }
            }
            records.push_back(r);
        }
    }
    in.close();
}

void computeStats(const vector<Record>& records, double& mean, double& std_dev, int& valid, int& missing) {
    valid = 0; missing = 0;
    double sum = 0.0;
    for (const auto& r : records) {
        if (r.is_missing) missing++;
        else { valid++; sum += r.val; }
    }
    mean = valid > 0 ? sum / valid : 0.0;
    
    double sum_sq = 0.0;
    for (const auto& r : records) {
        if (!r.is_missing) sum_sq += (r.val - mean) * (r.val - mean);
    }
    std_dev = valid > 1 ? sqrt(sum_sq / (valid - 1)) : 0.0;
}

void imputeAndScore(vector<Record>& records, double mean, double std_dev) {
    for (auto& r : records) {
        if (r.is_missing) r.val = mean;
        r.zscore = std_dev > 0.0 ? (r.val - mean) / std_dev : 0.0;
    }
}

void writeReport(const string& repPath, const string& sumPath, const vector<Record>& records, double mean, double std_dev, int valid, int missing) {
    ofstream out(repPath);
    if (!out.is_open()) return;
    out << "id,value_imputed,zscore\n";
    out << fixed << setprecision(6);
    for (const auto& r : records) {
        out << r.id << "," << r.val << "," << r.zscore << "\n";
    }
    out.close();

    ofstream sout(sumPath);
    if (!sout.is_open()) return;
    sout << fixed << setprecision(6);
    sout << "valid_count=" << valid << "\nmissing_count=" << missing << "\nmean=" << mean << "\nstd=" << std_dev << "\n";
    sout.close();
}

int main() {
    vector<Record> records;
    parseCSV("data/data_b1.csv", records);
    double mean, std_dev; int valid, missing;
    computeStats(records, mean, std_dev, valid, missing);
    imputeAndScore(records, mean, std_dev);
    writeReport("output/report_b1.csv", "output/summary_b1.txt", records, mean, std_dev, valid, missing);
    return 0;
}

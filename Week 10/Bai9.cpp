#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>

using namespace std;

void readData(const string& path, vector<double>& a) {
    ifstream in(path); if (!in.is_open()) return;
    string line; if (getline(in, line)) {}
    while (getline(in, line)) {
        if (line.empty()) continue;
        try { a.push_back(stod(line)); } catch(...) {}
    }
    in.close();
}

int main() {
    vector<double> vals;
    readData("data/values_b9.csv", vals);
    if (vals.empty()) return 1;

    vector<double> sorted_vals = vals;
    sort(sorted_vals.begin(), sorted_vals.end());
    
    int n = sorted_vals.size();
    double q1 = sorted_vals[n / 4];
    double q3 = sorted_vals[(3 * n) / 4];
    double iqr = q3 - q1;
    
    double lower = q1 - 1.5 * iqr;
    double upper = q3 + 1.5 * iqr;

    ofstream out("output/outliers_b9.csv");
    if (!out.is_open()) return 1;
    out << "index,value\n";
    int n_outliers = 0;
    for (size_t i = 0; i < vals.size(); ++i) {
        if (vals[i] < lower || vals[i] > upper) {
            out << i << "," << fixed << setprecision(6) << vals[i] << "\n";
            n_outliers++;
        }
    }
    out.close();

    ofstream sout("output/summary_b9.txt");
    if (!sout.is_open()) return 1;
    sout << fixed << setprecision(6);
    sout << "Q1: " << q1 << "\nQ3: " << q3 << "\nIQR: " << iqr << "\nOutliers: " << n_outliers << "\n";
    sout.close();

    return 0;
}

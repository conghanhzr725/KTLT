#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <cmath>

using namespace std;

double calcVariance(const vector<double>& a, double mean) {
    long double var = 0;
    for (double x : a) {
        var += (x - mean) * (x - mean);
    }
    return (double)(var / a.size());
}

bool readArray(const string& path, vector<double>& a) {
    ifstream in(path);
    if (!in.is_open()) { cerr << "Không thể mở file\n"; return false; }
    int n;
    if (in >> n) {
        double v;
        for (int i=0; i<n && in>>v; ++i) a.push_back(v);
    }
    in.close();
    return true;
}

bool computeAndSaveStats(const string& outPath, const vector<double>& a) {
    ofstream out(outPath);
    if (!out.is_open()) { cerr << "Không thể mở file output\n"; return false; }
    if (a.empty()) {
        out << "Rỗng\n";
    } else {
        long double sum = 0;
        for (double v : a) sum += v;
        double mean = (double)(sum / a.size());
        double var = 0, std_dev = 0;
        if (a.size() > 1) {
            var = calcVariance(a, mean);
            std_dev = sqrt(var);
        }
        out << fixed << setprecision(6);
        out << "mean=" << mean << " / variance=" << var << " / std=" << std_dev << "\n";
    }
    out.close();
    return true;
}

int main() {
    vector<double> a;
    if (!readArray("data/array_b1.txt", a)) return 1;
    
    if (!computeAndSaveStats("output/output_b4.txt", a)) return 1;
    
    return 0;
}

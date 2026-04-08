#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>

using namespace std;

void readData(const string& path, vector<double>& a, int& k) {
    ifstream in(path); if (!in.is_open()) return;
    if (in >> k) {
        double v; while (in >> v) a.push_back(v);
    }
    in.close();
}

void computeRolling(const vector<double>& a, int k, const string& path) {
    ofstream out(path); if (!out.is_open()) return;
    int n = a.size();
    if (k <= 0 || k > n) { out << "INVALID K\n"; out.close(); return; }
    
    out << "index,rolling_mean,rolling_max,rolling_min\n";
    out << fixed << setprecision(6);
    
    for (int i = 0; i <= n - k; ++i) {
        double sum = 0.0;
        double rmax = a[i], rmin = a[i];
        for (int j = 0; j < k; ++j) {
            double v = a[i+j];
            sum += v;
            if (v > rmax) rmax = v;
            if (v < rmin) rmin = v;
        }
        out << i << "," << sum/k << "," << rmax << "," << rmin << "\n";
    }
    out.close();
}

int main() {
    vector<double> a; int k;
    readData("data/data_b7.csv", a, k);
    computeRolling(a, k, "output/multi_rolling_b7.csv");
    return 0;
}

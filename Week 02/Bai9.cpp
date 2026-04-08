#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>

using namespace std;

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

bool generateHistogram(const string& outPath, const vector<double>& a, int k) {
    ofstream out(outPath);
    if (!out.is_open()) { cerr << "Không thể mở file output\n"; return false; }
    
    if (a.empty() || k <= 0) {
        out << "Rỗng\n";
        out.close();
        return true;
    }
    
    double min_v = a[0], max_v = a[0];
    for (double v : a) {
        if (v < min_v) min_v = v;
        if (v > max_v) max_v = v;
    }
    
    double bin_size = (max_v - min_v) / k;
    if (bin_size == 0) bin_size = 1;
    
    vector<int> counts(k, 0);
    for (double v : a) {
        int bin = (v - min_v) / bin_size;
        if (bin >= k) bin = k - 1;
        if (bin < 0) bin = 0;
        counts[bin]++;
    }
    
    out << fixed << setprecision(6);
    for (int i=0; i<k; ++i) {
        double lo = min_v + i * bin_size;
        double hi = min_v + (i + 1) * bin_size;
        out << "[" << lo << ", " << hi << "): " << counts[i] << "\n";
    }
    
    out.close();
    return true;
}

int main() {
    vector<double> a;
    if (!readArray("data/array_b1.txt", a)) return 1;
    
    int k = 3; // hardcoded 3 bins
    if (!generateHistogram("output/histogram_b9.txt", a, k)) return 1;
    
    return 0;
}

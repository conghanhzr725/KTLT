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

void findMinMax(const vector<double>& a, double& min_v, double& max_v) {
    if (a.empty()) return;
    min_v = a[0]; 
    max_v = a[0];
    for (double v : a) {
        if (v < min_v) min_v = v;
        if (v > max_v) max_v = v;
    }
}

bool normalizeAndSave(const string& outPath, const vector<double>& a) {
    ofstream out(outPath);
    if (!out.is_open()) { cerr << "Không thể mở file output\n"; return false; }
    
    out << "i,original,scaled\n";
    if (!a.empty()) {
        double min_v, max_v;
        findMinMax(a, min_v, max_v);
        
        out << fixed << setprecision(6);
        for (int i=0; i<(int)a.size(); ++i) {
            double scaled = 0;
            if (max_v > min_v) scaled = (a[i] - min_v) / (max_v - min_v);
            out << i << "," << a[i] << "," << scaled << "\n";
        }
    }
    out.close();
    return true;
}

int main() {
    vector<double> a;
    if (!readArray("data/array_b1.txt", a)) return 1;
    
    if (!normalizeAndSave("output/normalized_b7.csv", a)) return 1;
    
    return 0;
}

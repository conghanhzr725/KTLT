#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <string>

using namespace std;

// Đọc mảng số thực từ file
bool readArray(const string& path, vector<double>& a) {
    ifstream in(path);
    if (!in.is_open()) { cerr << "Không thể mở file " << path << "\n"; return false; }
    int n;
    if (in >> n) {
        double v;
        for (int i = 0; i < n && in >> v; ++i) a.push_back(v);
    }
    in.close();
    return true;
}

// Đọc số bin k từ config file
bool readConfig(const string& path, int& k) {
    ifstream cfg(path);
    if (!cfg.is_open()) { cerr << "Không thể mở file config " << path << "\n"; return false; }
    if (!(cfg >> k) || k <= 0) {
        cerr << "Giá trị k không hợp lệ\n";
        return false;
    }
    cfg.close();
    return true;
}

// Tính histogram k bins, trả về vector đếm và thông tin bins
struct BinInfo {
    double lo;
    double hi;
    int    count;
};

vector<BinInfo> buildHistogram(const vector<double>& a, int k) {
    vector<BinInfo> bins;
    if (a.empty() || k <= 0) return bins;
    double minVal = a[0], maxVal = a[0];
    for (double v : a) {
        if (v < minVal) minVal = v;
        if (v > maxVal) maxVal = v;
    }
    double binSize = (maxVal - minVal) / k;
    if (binSize == 0) binSize = 1.0;
    bins.resize(k);
    for (int i = 0; i < k; ++i) {
        bins[i] = { minVal + i * binSize, minVal + (i + 1) * binSize, 0 };
    }
    for (double v : a) {
        int bin = static_cast<int>((v - minVal) / binSize);
        if (bin >= k) bin = k - 1;
        if (bin < 0)  bin = 0;
        bins[bin].count++;
    }
    return bins;
}

// Ghi histogram ra file
bool writeHistogram(const string& outPath, const vector<BinInfo>& bins) {
    ofstream out(outPath);
    if (!out.is_open()) { cerr << "Không thể mở file output " << outPath << "\n"; return false; }
    out << fixed << setprecision(6);
    for (const auto& b : bins) {
        out << "[" << b.lo << ", " << b.hi << "): " << b.count << "\n";
    }
    if (bins.empty()) out << "Rỗng\n";
    out.close();
    return true;
}

int main() {
    const string inputPath  = "data/array_b1.txt";
    const string configPath = "data/config_b9.txt";
    const string outputPath = "output/histogram_b9.txt";

    vector<double> a;
    if (!readArray(inputPath, a)) return 1;

    int k = 0;
    if (!readConfig(configPath, k)) return 1;

    vector<BinInfo> bins = buildHistogram(a, k);
    if (!writeHistogram(outputPath, bins)) return 1;

    return 0;
}

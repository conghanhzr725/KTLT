#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <string>

using namespace std;

bool readArray(const string& path, vector<double>& arr) {
    ifstream inFile(path);
    if (!inFile.is_open()) {
        cerr << "Không thể mỏ file" << path << endl;
        return false;
    }
    int n;
    if (!(inFile >> n)) return true;
    double val;
    for (int i = 0; i < n && inFile >> val; ++i) {
        arr.push_back(val);
    }
    inFile.close();
    return true;
}

double calcMean(const vector<double>& a) {
    if (a.empty()) return 0.0;
    double sum = 0;
    for (double v : a) sum += v;
    return sum / a.size();
}

bool processArray(const string& outPath, const vector<double>& a) {
    ofstream outFile(outPath);
    if (!outFile.is_open()) {
        cerr << "Không thể mở file output" << outPath << endl;
        return false;
    }
    
    if (a.empty()) {
        outFile << "Rỗng\n";
    } else {
        double min_v = a[0], max_v = a[0];
        for (double v : a) {
            if (v < min_v) min_v = v;
            if (v > max_v) max_v = v;
        }
        double mean_v = calcMean(a);
        outFile << fixed << setprecision(6);
        outFile << "min=" << min_v << " / max=" << max_v << " / mean=" << mean_v << "\n";
    }
    outFile.close();
    return true;
}

int main() {
    string inputPath = "data/array_b1.txt";
    string outputPath = "output/output_b1.txt";
    
    vector<double> a;
    if (!readArray(inputPath, a)) return 1;
    if (!processArray(outputPath, a)) return 1;
    
    return 0;
}

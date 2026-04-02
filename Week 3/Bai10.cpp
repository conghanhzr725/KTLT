#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>

using namespace std;

bool readArray(const string& path, vector<double>& a) {
    ifstream inA(path);
    if (!inA.is_open()) { cerr << "Không thể mở file mảng\n"; return false; }
    int n;
    if (inA >> n) {
        double v;
        for (int i=0; i<n && inA>>v; ++i) a.push_back(v);
    }
    inA.close();
    return true;
}

bool readConfig(const string& path, int& minLen) {
    ifstream cIn(path);
    if (!cIn.is_open()) { cerr << "Không thể mở file config\n"; return false; }
    if (!(cIn >> minLen)) minLen = 1;
    cIn.close();
    return true;
}

void findMaxAverageSubarray(const vector<double>& a, int minLen, double& max_mean, int& best_l, int& best_r, int& best_len) {
    vector<double> pre(a.size(), 0);
    pre[0] = a[0];
    for (size_t i=1; i<a.size(); ++i) pre[i] = pre[i-1] + a[i];

    max_mean = -1e18;
    best_l = -1; best_r = -1; best_len = -1;

    for (int l = 0; l < (int)a.size(); ++l) {
        for (int r = l + minLen - 1; r < (int)a.size(); ++r) {
            double sum = pre[r] - (l > 0 ? pre[l-1] : 0);
            int len = r - l + 1;
            double mean = sum / len;
            
            if (mean > max_mean) {
                max_mean = mean;
                best_l = l;
                best_r = r;
                best_len = len;
            } else if (mean == max_mean) {
                if (len > best_len) {
                    best_l = l;
                    best_r = r;
                    best_len = len;
                } else if (len == best_len && l < best_l) {
                    best_l = l;
                    best_r = r;
                }
            }
        }
    }
}

bool writeOutput(const string& outPath, int n, int minLen, double max_mean, int best_l, int best_r, int best_len) {
    ofstream out(outPath);
    if (!out.is_open()) { cerr << "Không thể mở file output\n"; return false; }

    if (n < minLen) {
        out << "IMPOSSIBLE\n";
    } else {
        out << fixed << setprecision(6);
        out << max_mean << " " << best_l << " " << best_r << " " << best_len << "\n";
    }
    
    out.close();
    return true;
}

int main() {
    vector<double> a;
    if (!readArray("data/array.txt", a)) return 1;

    int minLen;
    if (!readConfig("data/config_b10.txt", minLen)) return 1;

    double max_mean = 0;
    int best_l = -1, best_r = -1, best_len = -1;
    
    if ((int)a.size() >= minLen) {
        findMaxAverageSubarray(a, minLen, max_mean, best_l, best_r, best_len);
    }

    if (!writeOutput("output/output_b10.txt", a.size(), minLen, max_mean, best_l, best_r, best_len)) return 1;
    
    return 0;
}

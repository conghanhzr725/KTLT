#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

bool readArray(const string& path, vector<long long>& a) {
    ifstream inA(path);
    if (!inA.is_open()) { cerr << "Không thể mở file mảng\n"; return false; }
    int n;
    if (inA >> n) {
        long long v;
        for (int i=0; i<n && inA>>v; ++i) a.push_back(v);
    }
    inA.close();
    return true;
}

void findMaxSubarray(const vector<long long>& a, long long& max_sum, int& best_l, int& best_r) {
    if (a.empty()) return;
    
    vector<long long> pre(a.size(), 0);
    pre[0] = a[0];
    for(size_t i=1; i<a.size(); ++i) pre[i] = pre[i-1] + a[i];

    max_sum = a[0];
    best_l = 0;
    best_r = 0;
    
    long long min_pre = 0;
    int min_pre_idx = -1;

    for (int r = 0; r < (int)a.size(); ++r) {
        long long current_sum = pre[r] - min_pre;
        if (current_sum > max_sum || r == 0) {
            max_sum = current_sum;
            best_l = min_pre_idx + 1;
            best_r = r;
        }
        if (pre[r] < min_pre) {
            min_pre = pre[r];
            min_pre_idx = r;
        }
    }
}

bool writeOutput(const string& outPath, const vector<long long>& a, long long max_sum, int best_l, int best_r) {
    ofstream out(outPath);
    if (!out.is_open()) { cerr << "Không thể mở file output\n"; return false; }

    if (a.empty()) {
        out << "EMPTY\n";
    } else {
        out << max_sum << " " << best_l << " " << best_r << "\n";
    }
    
    out.close();
    return true;
}

int main() {
    vector<long long> a;
    if (!readArray("data/array.txt", a)) return 1;

    long long max_sum = 0;
    int best_l = -1, best_r = -1;
    if (!a.empty()) {
        findMaxSubarray(a, max_sum, best_l, best_r);
    }

    if (!writeOutput("output/output_b7.txt", a, max_sum, best_l, best_r)) return 1;

    return 0;
}

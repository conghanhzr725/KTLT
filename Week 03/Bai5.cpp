#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_map>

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

bool readConfig(const string& path, long long& K) {
    ifstream cIn(path);
    if (!cIn.is_open()) { cerr << "Không thể mở file config\n"; return false; }
    if (!(cIn >> K)) K = 0;
    cIn.close();
    return true;
}

int countRangesEqK(const vector<long long>& a, long long K, int& firstL, int& firstR) {
    unordered_map<long long, int> freq; 
    unordered_map<long long, int> counts;
    freq[0] = -1; 
    counts[0] = 1;
    
    long long current_pre = 0;
    int total_count = 0;
    firstL = -1;
    firstR = -1;
    
    for (int i = 0; i < (int)a.size(); ++i) {
        current_pre += a[i];
        long long target = current_pre - K;
        
        if (counts.count(target)) {
            total_count += counts[target];
            if (firstL == -1) {
                firstL = freq[target] + 1;
                firstR = i;
            }
        }
        
        if (freq.find(current_pre) == freq.end()) {
            freq[current_pre] = i;
        }
        counts[current_pre]++;
    }
    return total_count;
}

bool writeOutput(const string& outPath, int ans, int firstL, int firstR) {
    ofstream out(outPath);
    if (!out.is_open()) { cerr << "Không thể mở file output\n"; return false; }
    out << "count=" << ans << "\n";
    if (ans > 0) {
        out << "first_range=[" << firstL << "," << firstR << "]\n";
    }
    out.close();
    return true;
}

int main() {
    vector<long long> a;
    if (!readArray("data/array.txt", a)) return 1;

    long long K;
    if (!readConfig("data/config_b5.txt", K)) return 1;

    int firstL, firstR;
    int ans = countRangesEqK(a, K, firstL, firstR);

    if (!writeOutput("output/output_b5.txt", ans, firstL, firstR)) return 1;
    
    return 0;
}

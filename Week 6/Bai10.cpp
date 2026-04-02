#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_map>

using namespace std;

typedef vector<vector<long long>> FMatrix;

bool readMatrix(const string& path, FMatrix& mat, int& m, int& n) {
    ifstream in(path);
    if (!in.is_open()) { cerr << "Không thể mở file " << path << "\n"; return false; }
    if (in >> m >> n) {
        mat.assign(m, vector<long long>(n, 0));
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (!(in >> mat[i][j])) mat[i][j] = 0;
            }
        }
    } else {
        m = 0; n = 0;
    }
    in.close();
    return true;
}

bool readConfig(const string& path, long long& K) {
    ifstream in(path);
    if (!in.is_open()) { cerr << "Không thể mở file " << path << "\n"; return false; }
    if (!(in >> K)) K = 0;
    in.close();
    return true;
}

int countSubmatrixEqK(const FMatrix& a, long long K) {
    if (a.empty() || a[0].empty()) return 0;
    int m = a.size(), n = a[0].size();
    int count = 0;
    
    for (int r1 = 0; r1 < m; ++r1) {
        vector<long long> rowSum(n, 0);
        for (int r2 = r1; r2 < m; ++r2) {
            for (int c = 0; c < n; ++c) {
                rowSum[c] += a[r2][c];
            }
            
            unordered_map<long long, int> freq;
            freq[0] = 1;
            long long currentPre = 0;
            
            for (int c = 0; c < n; ++c) {
                currentPre += rowSum[c];
                long long target = currentPre - K;
                if (freq.count(target)) {
                    count += freq[target];
                }
                freq[currentPre]++;
            }
        }
    }
    return count;
}

bool writeOutput(const string& path, int count) {
    ofstream out(path);
    if (!out.is_open()) { cerr << "Không thể mở file " << path << "\n"; return false; }
    out << "count=" << count << "\n";
    out.close();
    return true;
}

int main() {
    FMatrix mat;
    int m, n;
    if (!readMatrix("data/matrix_b10.txt", mat, m, n)) return 1;

    long long K;
    if (!readConfig("data/config_b10.txt", K)) return 1;

    int count = countSubmatrixEqK(mat, K);

    if (!writeOutput("output/output_b10.txt", count)) return 1;

    return 0;
}

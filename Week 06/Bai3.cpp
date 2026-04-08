#include <iostream>
#include <fstream>
#include <vector>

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

FMatrix buildPre2D(const FMatrix& a) {
    if (a.empty() || a[0].empty()) return FMatrix();
    int m = a.size(), n = a[0].size();
    FMatrix pre(m, vector<long long>(n, 0));
    
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            long long val = a[i][j];
            long long top = (i > 0) ? pre[i-1][j] : 0;
            long long left = (j > 0) ? pre[i][j-1] : 0;
            long long topLeft = (i > 0 && j > 0) ? pre[i-1][j-1] : 0;
            pre[i][j] = val + top + left - topLeft;
        }
    }
    return pre;
}

bool writePre2D(const string& path, const FMatrix& pre) {
    ofstream out(path);
    if (!out.is_open()) { cerr << "Không thể mở file " << path << "\n"; return false; }
    for (size_t i = 0; i < pre.size(); ++i) {
        for (size_t j = 0; j < pre[i].size(); ++j) {
            out << i << " " << j << " " << pre[i][j] << "\n";
        }
    }
    out.close();
    return true;
}

int main() {
    FMatrix mat;
    int m, n;
    if (!readMatrix("data/matrix_b3.txt", mat, m, n)) return 1;

    FMatrix pre = buildPre2D(mat);

    if (!writePre2D("output/pre2d_b3.txt", pre)) return 1;

    return 0;
}

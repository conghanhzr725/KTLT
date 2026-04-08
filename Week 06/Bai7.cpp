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
            long long top = (i > 0) ? pre[i-1][j] : 0;
            long long left = (j > 0) ? pre[i][j-1] : 0;
            long long topLeft = (i > 0 && j > 0) ? pre[i-1][j-1] : 0;
            pre[i][j] = a[i][j] + top + left - topLeft;
        }
    }
    return pre;
}

void findMaxSubmatrix(const FMatrix& pre, long long& max_sum, int& bx1, int& by1, int& bx2, int& by2) {
    if (pre.empty() || pre[0].empty()) return;
    int m = pre.size(), n = pre[0].size();
    max_sum = -1e18; 
    
    for (int x1 = 0; x1 < m; ++x1) {
        for (int y1 = 0; y1 < n; ++y1) {
            for (int x2 = x1; x2 < m; ++x2) {
                for (int y2 = y1; y2 < n; ++y2) {
                    long long total = pre[x2][y2];
                    long long top = (x1 > 0) ? pre[x1-1][y2] : 0;
                    long long left = (y1 > 0) ? pre[x2][y1-1] : 0;
                    long long topLeft = (x1 > 0 && y1 > 0) ? pre[x1-1][y1-1] : 0;
                    long long sum = total - top - left + topLeft;
                    
                    if (sum > max_sum) {
                        max_sum = sum;
                        bx1 = x1; by1 = y1; bx2 = x2; by2 = y2;
                    }
                }
            }
        }
    }
}

bool writeOutput(const string& path, long long max_sum, int bx1, int by1, int bx2, int by2) {
    ofstream out(path);
    if (!out.is_open()) { cerr << "Không thể mở file " << path << "\n"; return false; }
    out << max_sum << " " << bx1 << " " << by1 << " " << bx2 << " " << by2 << "\n";
    out.close();
    return true;
}

int main() {
    FMatrix mat;
    int m, n;
    if (!readMatrix("data/matrix_b7.txt", mat, m, n)) return 1;

    FMatrix pre = buildPre2D(mat);

    long long max_sum = 0;
    int bx1 = -1, by1 = -1, bx2 = -1, by2 = -1;
    if (m > 0 && n > 0) {
        findMaxSubmatrix(pre, max_sum, bx1, by1, bx2, by2);
    }

    if (!writeOutput("output/output_b7.txt", max_sum, bx1, by1, bx2, by2)) return 1;

    return 0;
}

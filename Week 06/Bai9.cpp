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

FMatrix rotateMatrix90(const FMatrix& a) {
    if (a.empty() || a[0].empty()) return FMatrix();
    int m = a.size();
    int n = a[0].size();
    FMatrix rot(n, vector<long long>(m, 0));
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            rot[j][m - 1 - i] = a[i][j];
        }
    }
    return rot;
}

bool writeMatrix(const string& path, const FMatrix& mat) {
    ofstream out(path);
    if (!out.is_open()) { cerr << "Không thể mở file " << path << "\n"; return false; }
    for (size_t i = 0; i < mat.size(); ++i) {
        for (size_t j = 0; j < mat[i].size(); ++j) {
            out << mat[i][j] << (j + 1 == mat[i].size() ? "" : " ");
        }
        out << "\n";
    }
    out.close();
    return true;
}

int main() {
    FMatrix mat;
    int m, n;
    if (!readMatrix("data/matrix_b9.txt", mat, m, n)) return 1;

    FMatrix rot = rotateMatrix90(mat);

    if (!writeMatrix("output/rotated_b9.txt", rot)) return 1;

    return 0;
}

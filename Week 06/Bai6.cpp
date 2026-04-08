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

bool multiplyMatrix(const FMatrix& A, const FMatrix& B, FMatrix& C) {
    if (A.empty() || B.empty() || A[0].empty() || B[0].empty()) return false;
    int m = A.size();
    int kA = A[0].size();
    int kB = B.size();
    int n = B[0].size();
    
    if (kA != kB) return false;
    
    C.assign(m, vector<long long>(n, 0));
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            for (int k = 0; k < kA; ++k) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    return true;
}

bool writeMatrix(const string& path, const FMatrix& mat, bool success) {
    ofstream out(path);
    if (!out.is_open()) { cerr << "Không thể mở file " << path << "\n"; return false; }
    if (!success) {
        out << "INCOMPATIBLE\n";
    } else {
        for (size_t i = 0; i < mat.size(); ++i) {
            for (size_t j = 0; j < mat[i].size(); ++j) {
                out << mat[i][j] << (j + 1 == mat[i].size() ? "" : " ");
            }
            out << "\n";
        }
    }
    out.close();
    return true;
}

int main() {
    FMatrix A, B, C;
    int mA, nA, mB, nB;
    if (!readMatrix("data/matA_b6.txt", A, mA, nA)) return 1;
    if (!readMatrix("data/matB_b6.txt", B, mB, nB)) return 1;

    bool success = multiplyMatrix(A, B, C);

    if (!writeMatrix("output/output_b6.txt", C, success)) return 1;

    return 0;
}

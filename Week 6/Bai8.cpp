#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

typedef vector<vector<long long>> FMatrix;

bool readMatrix(const string& path, FMatrix& mat, int& n) {
    ifstream in(path);
    if (!in.is_open()) { cerr << "Không thể mở file " << path << "\n"; return false; }
    if (in >> n) {
        mat.assign(n, vector<long long>(n, 0));
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                if (!(in >> mat[i][j])) mat[i][j] = 0;
            }
        }
    } else {
        n = 0;
    }
    in.close();
    return true;
}

bool isUpperTriangle(const FMatrix& mat) {
    if (mat.empty()) return true;
    int n = mat.size();
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < i; ++j) {
            if (mat[i][j] != 0) return false;
        }
    }
    return true;
}

bool isLowerTriangle(const FMatrix& mat) {
    if (mat.empty()) return true;
    int n = mat.size();
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (mat[i][j] != 0) return false;
        }
    }
    return true;
}

bool writeOutput(const string& path, bool upper, bool lower) {
    ofstream out(path);
    if (!out.is_open()) { cerr << "Không thể mở file " << path << "\n"; return false; }
    out << "is_upper=" << (upper ? 1 : 0) << " / is_lower=" << (lower ? 1 : 0) << "\n";
    out.close();
    return true;
}

int main() {
    FMatrix mat;
    int n;
    if (!readMatrix("data/matrix_b8.txt", mat, n)) return 1;

    bool upper = isUpperTriangle(mat);
    bool lower = isLowerTriangle(mat);

    if (!writeOutput("output/output_b8.txt", upper, lower)) return 1;

    return 0;
}

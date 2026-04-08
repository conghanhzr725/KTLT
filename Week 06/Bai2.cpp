#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

bool readMatrix(const string& path, vector<vector<long long>>& mat, int& n) {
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

bool isSymmetric(const vector<vector<long long>>& a) {
    if (a.empty()) return true;
    int n = a.size();
    int m = a[0].size();
    if (n != m) return false;
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (a[i][j] != a[j][i]) return false;
        }
    }
    return true;
}

bool writeOutput(const string& path, bool symmetric) {
    ofstream out(path);
    if (!out.is_open()) { cerr << "Không thể mở file " << path << "\n"; return false; }
    out << "is_symmetric=" << (symmetric ? 1 : 0) << "\n";
    out.close();
    return true;
}

int main() {
    vector<vector<long long>> mat;
    int n;
    if (!readMatrix("data/matrix_b2.txt", mat, n)) return 1;

    bool symmetric = isSymmetric(mat);

    if (!writeOutput("output/output_b2.txt", symmetric)) return 1;

    return 0;
}

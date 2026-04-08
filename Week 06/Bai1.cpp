#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

bool readMatrix(const string& path, vector<vector<long long>>& mat, int& m, int& n) {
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

vector<long long> rowSums(const vector<vector<long long>>& mat) {
    vector<long long> sums;
    if (mat.empty() || mat[0].empty()) return sums;
    for (size_t i = 0; i < mat.size(); ++i) {
        long long sum = 0;
        for (size_t j = 0; j < mat[i].size(); ++j) sum += mat[i][j];
        sums.push_back(sum);
    }
    return sums;
}

vector<long long> colSums(const vector<vector<long long>>& mat) {
    vector<long long> sums;
    if (mat.empty() || mat[0].empty()) return sums;
    int m = mat.size(), n = mat[0].size();
    for (int j = 0; j < n; ++j) {
        long long sum = 0;
        for (int i = 0; i < m; ++i) sum += mat[i][j];
        sums.push_back(sum);
    }
    return sums;
}

bool writeSums(const string& path, const vector<long long>& sums) {
    ofstream out(path);
    if (!out.is_open()) { cerr << "Không thể mở file " << path << "\n"; return false; }
    for (size_t i = 0; i < sums.size(); ++i) {
        out << i << " " << sums[i] << "\n";
    }
    out.close();
    return true;
}

int main() {
    vector<vector<long long>> mat;
    int m, n;
    if (!readMatrix("data/matrix_b1.txt", mat, m, n)) return 1;

    vector<long long> rSums = rowSums(mat);
    vector<long long> cSums = colSums(mat);

    if (!writeSums("output/row_sums_b1.txt", rSums)) return 1;
    if (!writeSums("output/col_sums_b1.txt", cSums)) return 1;

    return 0;
}

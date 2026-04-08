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

void checkDiagonalMatrix(const vector<vector<long long>>& a, long long& mainSum, long long& antiSum, bool& isDiagonal) {
    mainSum = 0;
    antiSum = 0;
    isDiagonal = true;
    if (a.empty()) return;
    
    int n = a.size();
    for (int i = 0; i < n; ++i) {
        mainSum += a[i][i];
        antiSum += a[i][n - 1 - i];
        for (int j = 0; j < n; ++j) {
            if (i != j && a[i][j] != 0) {
                isDiagonal = false;
            }
        }
    }
}

bool writeOutput(const string& path, long long mainSum, long long antiSum, bool isDiagonal) {
    ofstream out(path);
    if (!out.is_open()) { cerr << "Không thể mở file " << path << "\n"; return false; }
    out << "main_diag_sum=" << mainSum << " / anti_diag_sum=" << antiSum << " / is_diagonal=" << (isDiagonal ? 1 : 0) << "\n";
    out.close();
    return true;
}

int main() {
    vector<vector<long long>> mat;
    int n;
    if (!readMatrix("data/matrix_b5.txt", mat, n)) return 1;

    long long mainSum, antiSum;
    bool isDiagonal;
    checkDiagonalMatrix(mat, mainSum, antiSum, isDiagonal);

    if (!writeOutput("output/output_b5.txt", mainSum, antiSum, isDiagonal)) return 1;

    return 0;
}

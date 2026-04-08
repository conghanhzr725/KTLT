#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>

using namespace std;

long long gcd(long long a, long long b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b != 0) { long long r = a % b; a = b; b = r; }
    return a;
}

struct Fraction { long long num; long long den; };

bool normalize(Fraction& f) {
    if (f.den == 0) return false;
    if (f.num == 0) { f.den = 1; return true; }
    if (f.den < 0) { f.num = -f.num; f.den = -f.den; }
    long long g = gcd(f.num, f.den);
    f.num /= g; f.den /= g;
    return true;
}

Fraction addFrac(const Fraction& a, const Fraction& b) {
    Fraction res = {a.num * b.den + b.num * a.den, a.den * b.den};
    normalize(res);
    return res;
}

Fraction mulFrac(const Fraction& a, const Fraction& b) {
    Fraction res = {a.num * b.num, a.den * b.den};
    normalize(res);
    return res;
}

typedef vector<vector<Fraction>> FMatrix;

bool readMat(const string& path, FMatrix& mat) {
    ifstream in(path);
    if (!in.is_open()) return false;
    int m, n;
    if (in >> m >> n) {
        mat.assign(m, vector<Fraction>(n, {0, 1}));
        string s;
        for (int i=0; i<m; ++i) {
            for (int j=0; j<n; ++j) {
                if (in >> s) {
                    size_t pos = s.find('/');
                    if (pos != string::npos) {
                        mat[i][j].num = stoll(s.substr(0, pos));
                        mat[i][j].den = stoll(s.substr(pos + 1));
                        normalize(mat[i][j]);
                    }
                }
            }
        }
    }
    in.close();
    return true;
}

bool addMatrix(const FMatrix& A, const FMatrix& B, FMatrix& C) {
    if (A.empty() || B.empty()) return false;
    int m = A.size(), n = A[0].size();
    if (m != (int)B.size() || n != (int)B[0].size()) return false;
    C.assign(m, vector<Fraction>(n));
    for (int i=0; i<m; ++i) {
        for (int j=0; j<n; ++j) C[i][j] = addFrac(A[i][j], B[i][j]);
    }
    return true;
}

bool mulMatrix(const FMatrix& A, const FMatrix& B, FMatrix& C) {
    if (A.empty() || B.empty()) return false;
    int m = A.size(), k = A[0].size(), n = B[0].size();
    if (k != (int)B.size()) return false;
    C.assign(m, vector<Fraction>(n, {0, 1}));
    for (int i=0; i<m; ++i) {
        for (int j=0; j<n; ++j) {
            for (int x=0; x<k; ++x) C[i][j] = addFrac(C[i][j], mulFrac(A[i][x], B[x][j]));
        }
    }
    return true;
}

void printMat(ofstream& out, const FMatrix& M, const string& title) {
    out << title << "\n";
    if (M.empty()) { out << "INCOMPATIBLE\n"; return; }
    for (const auto& row : M) {
        for (size_t i=0; i<row.size(); ++i) {
            out << row[i].num << "/" << row[i].den << (i+1 == row.size() ? "" : " ");
        }
        out << "\n";
    }
}

int main() {
    FMatrix A, B, C_add, C_mul;
    readMat("data/matA_b5.csv", A);
    readMat("data/matB_b5.csv", B);
    
    ofstream out("output/result_b5.csv");
    if (!addMatrix(A, B, C_add)) C_add.clear();
    printMat(out, C_add, "===A+B===");
    
    if (!mulMatrix(A, B, C_mul)) C_mul.clear();
    printMat(out, C_mul, "===A*B===");
    out.close();
    return 0;
}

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
    normalize(res); return res;
}

Fraction mulFrac(const Fraction& a, const Fraction& b) {
    Fraction res = {a.num * b.num, a.den * b.den};
    normalize(res); return res;
}

typedef vector<vector<Fraction>> FMatrix;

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

bool sameMatrix(const FMatrix& A, const FMatrix& B) {
    if (A.size() != B.size()) return false;
    for (size_t i = 0; i < A.size(); ++i) {
        if (A[i].size() != B[i].size()) return false;
        for (size_t j = 0; j < A[i].size(); ++j) {
            if (A[i][j].num != B[i][j].num || A[i][j].den != B[i][j].den) return false;
        }
    }
    return true;
}

int main() {
    ifstream conf("data/config_b8.txt");
    int n = 0; if (conf.is_open()) { conf >> n; conf.close(); }
    if (n <= 0) return 1;

    FMatrix I(n, vector<Fraction>(n, {0, 1}));
    for (int i = 0; i < n; ++i) I[i][i] = {1, 1};

    ifstream in("data/matA_b8.csv");
    FMatrix A(n, vector<Fraction>(n, {0, 1}));
    if (in.is_open()) {
        int r, c;
        if (in >> r >> c && r == n && c == n) {
            string s;
            for (int i = 0; i < n; ++i) {
                for (int j = 0; j < n; ++j) {
                    if (in >> s) {
                        size_t pos = s.find('/');
                        if (pos != string::npos) {
                            A[i][j].num = stoll(s.substr(0, pos));
                            A[i][j].den = stoll(s.substr(pos + 1));
                            normalize(A[i][j]);
                        }
                    }
                }
            }
        }
        in.close();
    }

    FMatrix AI, IA;
    mulMatrix(A, I, AI);
    mulMatrix(I, A, IA);

    ofstream out("output/is_identity_product_b8.txt");
    out << "A*I==A: " << (sameMatrix(A, AI) ? "Yes" : "No") << "\n";
    out << "I*A==A: " << (sameMatrix(A, IA) ? "Yes" : "No") << "\n";
    out.close();

    return 0;
}

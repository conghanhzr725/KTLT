#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>

using namespace std;

typedef __int128 int128;

long long gcd(long long a, long long b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b != 0) {
        long long r = a % b;
        a = b;
        b = r;
    }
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

int cmpFrac(const Fraction& a, const Fraction& b) {
    int128 lhs = (int128)a.num * (int128)b.den;
    int128 rhs = (int128)b.num * (int128)a.den;
    if (lhs < rhs) return -1;
    if (lhs > rhs) return 1;
    return 0;
}

bool processFractions(const string& inPath, const string& outPath) {
    ifstream in(inPath);
    if (!in.is_open()) { cerr << "Không thể mở file " << inPath << "\n"; return false; }
    
    string line;
    if (getline(in, line)) { }

    Fraction min_f, max_f;
    bool first = true;

    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string n_str, d_str;
        if (getline(ss, n_str, ',') && getline(ss, d_str)) {
            Fraction f;
            try {
                f.num = stoll(n_str);
                f.den = stoll(d_str);
                if (normalize(f)) {
                    if (first) {
                        min_f = f; max_f = f; first = false;
                    } else {
                        if (cmpFrac(f, min_f) < 0) min_f = f;
                        if (cmpFrac(max_f, f) < 0) max_f = f;
                    }
                }
            } catch (...) {}
        }
    }
    in.close();

    ofstream out(outPath);
    if (!out.is_open()) { cerr << "Không thể mở file " << outPath << "\n"; return false; }
    if (first) {
        out << "EMPTY\n";
    } else {
        out << "min=" << min_f.num << "/" << min_f.den << " / max=" << max_f.num << "/" << max_f.den << "\n";
    }
    out.close();

    return true;
}

int main() {
    if (!processFractions("data/fractions_b7.csv", "output/output_b7.txt")) return 1;
    return 0;
}

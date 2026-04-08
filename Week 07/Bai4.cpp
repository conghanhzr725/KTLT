#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>

using namespace std;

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

struct Fraction {
    long long num;
    long long den;
};

bool normalize(Fraction& f) {
    if (f.den == 0) return false;
    if (f.num == 0) { f.den = 1; return true; }
    if (f.den < 0) { f.num = -f.num; f.den = -f.den; }
    long long g = gcd(f.num, f.den);
    f.num /= g; f.den /= g;
    return true;
}

Fraction addFrac(const Fraction& a, const Fraction& b) {
    Fraction res;
    res.num = a.num * b.den + b.num * a.den;
    res.den = a.den * b.den;
    normalize(res);
    return res;
}

bool sumFractions(const string& inPath, const string& outPath) {
    ifstream in(inPath);
    if (!in.is_open()) { cerr << "Không thể mở file " << inPath << "\n"; return false; }
    
    string line;
    if (getline(in, line)) { } // skip header

    int valid = 0, invalid = 0;
    Fraction sum = {0, 1};

    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string n_str, d_str;
        if (getline(ss, n_str, ',') && getline(ss, d_str)) {
            Fraction f = {stoll(n_str), stoll(d_str)};
            if (normalize(f)) {
                sum = addFrac(sum, f);
                valid++;
            } else {
                invalid++;
            }
        }
    }
    in.close();

    ofstream out(outPath);
    if (!out.is_open()) { cerr << "Không thể mở file " << outPath << "\n"; return false; }
    out << "valid=" << valid << " / invalid=" << invalid << " / sum=" << sum.num << "/" << sum.den << "\n";
    out.close();

    return true;
}

int main() {
    if (!sumFractions("data/fractions_b4.csv", "output/output_b4.txt")) return 1;
    return 0;
}

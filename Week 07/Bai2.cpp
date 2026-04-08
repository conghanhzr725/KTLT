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

Fraction subFrac(const Fraction& a, const Fraction& b) {
    Fraction res;
    res.num = a.num * b.den - b.num * a.den;
    res.den = a.den * b.den;
    normalize(res);
    return res;
}

bool processPairs(const string& inPath, const string& outPath) {
    ifstream in(inPath);
    if (!in.is_open()) { cerr << "Không thể mở file " << inPath << "\n"; return false; }
    ofstream out(outPath);
    if (!out.is_open()) { cerr << "Không thể mở file " << outPath << "\n"; return false; }

    string line;
    if (getline(in, line)) out << "sum_num,sum_den,diff_num,diff_den\n";

    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string n1s, d1s, n2s, d2s;
        if (getline(ss, n1s, ',') && getline(ss, d1s, ',') &&
            getline(ss, n2s, ',') && getline(ss, d2s)) {
            Fraction f1 = {stoll(n1s), stoll(d1s)};
            Fraction f2 = {stoll(n2s), stoll(d2s)};
            if (f1.den == 0 || f2.den == 0) {
                out << "INVALID,INVALID,INVALID,INVALID\n";
                continue;
            }
            normalize(f1); normalize(f2);
            Fraction sum = addFrac(f1, f2);
            Fraction diff = subFrac(f1, f2);
            out << sum.num << "," << sum.den << "," << diff.num << "," << diff.den << "\n";
        }
    }
    in.close(); out.close();
    return true;
}

int main() {
    if (!processPairs("data/pairs_b2.csv", "output/results_b2.csv")) return 1;
    return 0;
}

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

struct Fraction { long long num; long long den; };

bool normalize(Fraction& f) {
    if (f.den == 0) return false;
    if (f.num == 0) { f.den = 1; return true; }
    if (f.den < 0) { f.num = -f.num; f.den = -f.den; }
    long long g = gcd(f.num, f.den);
    f.num /= g; f.den /= g;
    return true;
}

Fraction mulFrac(const Fraction& a, const Fraction& b) {
    Fraction res;
    res.num = a.num * b.num;
    res.den = a.den * b.den;
    normalize(res);
    return res;
}

bool divFrac(const Fraction& a, const Fraction& b, Fraction& res) {
    if (b.num == 0 || b.den == 0) return false; // DIV_ZERO
    res.num = a.num * b.den;
    res.den = a.den * b.num;
    normalize(res);
    return true;
}

bool processPairsMultDiv(const string& inPath, const string& outPath) {
    ifstream in(inPath);
    if (!in.is_open()) { cerr << "Không thể mở file " << inPath << "\n"; return false; }
    ofstream out(outPath);
    if (!out.is_open()) { cerr << "Không thể mở file " << outPath << "\n"; return false; }

    string line;
    if (getline(in, line)) out << "prod_num,prod_den,quot_num,quot_den\n";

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
            Fraction prod = mulFrac(f1, f2);
            Fraction quot;
            if (divFrac(f1, f2, quot)) {
                out << prod.num << "," << prod.den << "," << quot.num << "," << quot.den << "\n";
            } else {
                out << prod.num << "," << prod.den << ",DIV_ZERO,DIV_ZERO\n";
            }
        }
    }
    in.close(); out.close();
    return true;
}

int main() {
    if (!processPairsMultDiv("data/pairs_b6.csv", "output/results_b6.csv")) return 1;
    return 0;
}

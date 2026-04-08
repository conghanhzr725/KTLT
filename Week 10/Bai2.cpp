#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>

using namespace std;

typedef __int128 int128;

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
    long long g = gcd(f.num, f.den); f.num /= g; f.den /= g;
    return true;
}

Fraction addFrac(const Fraction& a, const Fraction& b) {
    Fraction res = {a.num * b.den + b.num * a.den, a.den * b.den};
    normalize(res); return res;
}

void readFractions(const string& path, vector<Fraction>& raw, int& invalid) {
    ifstream in(path); invalid = 0;
    if (!in.is_open()) return;
    string line; if (getline(in, line)) {}
    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line); string n, d;
        if (getline(ss, n, ',') && getline(ss, d)) {
            try { raw.push_back({stoll(n), stoll(d)}); } catch(...) { invalid++; }
        } else { invalid++; }
    }
    in.close();
}

void filterAndNormalize(const vector<Fraction>& raw, vector<Fraction>& valid_fracs, int& invalid) {
    for (Fraction f : raw) {
        if (normalize(f)) valid_fracs.push_back(f);
        else invalid++;
    }
}

void sortFractions(vector<Fraction>& fracs) {
    sort(fracs.begin(), fracs.end(), [](const Fraction& a, const Fraction& b) {
        int128 lhs = (int128)a.num * (int128)b.den;
        int128 rhs = (int128)b.num * (int128)a.den;
        return lhs < rhs;
    });
}

void writeFractionReport(const string& path, const vector<Fraction>& fracs, int valid, int invalid) {
    ofstream out(path);
    if (!out.is_open()) return;
    Fraction sum = {0, 1};
    for (const auto& f : fracs) sum = addFrac(sum, f);
    out << "valid_count=" << valid << "\ninvalid_count=" << invalid << "\nsum=" << sum.num << "/" << sum.den << "\n";
    out << "num,den\n";
    for (const auto& f : fracs) out << f.num << "," << f.den << "\n";
    out.close();
}

int main() {
    vector<Fraction> raw, valid_fracs; int invalid = 0;
    readFractions("data/fractions_b2.csv", raw, invalid);
    filterAndNormalize(raw, valid_fracs, invalid);
    sortFractions(valid_fracs);
    writeFractionReport("output/fraction_out_b2.csv", valid_fracs, valid_fracs.size(), invalid);
    return 0;
}

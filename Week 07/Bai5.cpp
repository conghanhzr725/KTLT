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

int cmpFrac(const Fraction& a, const Fraction& b) {
    int128 lhs = (int128)a.num * (int128)b.den;
    int128 rhs = (int128)b.num * (int128)a.den;
    if (lhs < rhs) return -1;
    if (lhs > rhs) return 1;
    return 0;
}

bool inRange(const Fraction& f, const Fraction& lo, const Fraction& hi) {
    return cmpFrac(lo, f) <= 0 && cmpFrac(f, hi) <= 0;
}

bool processRangeFractions(const string& inPath, const string& confPath, const string& outPath) {
    ifstream conf(confPath);
    if (!conf.is_open()) { cerr << "Không mở được file config\n"; return false; }
    Fraction lo, hi;
    if (!(conf >> lo.num >> lo.den >> hi.num >> hi.den)) {
        lo = {0, 1}; hi = {0, 1};
    }
    conf.close();
    normalize(lo); normalize(hi);

    ifstream in(inPath);
    if (!in.is_open()) { cerr << "Không thể mở file mảng\n"; return false; }
    
    vector<Fraction> valid_fracs;
    int total_valid = 0, in_range = 0, out_range = 0;
    
    string line;
    if (getline(in, line)) { } 

    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string n_str, d_str;
        if (getline(ss, n_str, ',') && getline(ss, d_str)) {
            Fraction f = {stoll(n_str), stoll(d_str)};
            if (normalize(f)) {
                total_valid++;
                if (inRange(f, lo, hi)) {
                    in_range++;
                    valid_fracs.push_back(f);
                } else {
                    out_range++;
                }
            }
        }
    }
    in.close();

    sort(valid_fracs.begin(), valid_fracs.end(), [](const Fraction& a, const Fraction& b) {
        return cmpFrac(a, b) < 0;
    });

    ofstream out(outPath);
    if (!out.is_open()) { cerr << "Không mở được output\n"; return false; }
    out << "total_valid=" << total_valid << ", in_range=" << in_range << ", out_of_range=" << out_range << "\n";
    out << "num,den\n";
    for (const auto& f : valid_fracs) {
        out << f.num << "," << f.den << "\n";
    }
    out.close();

    return true;
}

int main() {
    if (!processRangeFractions("data/fractions_b5.csv", "data/config_b5.txt", "output/filtered_b5.csv")) return 1;
    return 0;
}

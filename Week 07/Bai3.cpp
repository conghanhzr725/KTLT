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

bool processAndSort(const string& inPath, const string& outPath) {
    ifstream in(inPath);
    if (!in.is_open()) { cerr << "Không thể mở file " << inPath << "\n"; return false; }
    
    vector<Fraction> fracs;
    string line;
    if (getline(in, line)) { } // skip header

    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string n_str, d_str;
        if (getline(ss, n_str, ',') && getline(ss, d_str)) {
            Fraction f = {stoll(n_str), stoll(d_str)};
            if (normalize(f)) {
                fracs.push_back(f);
            }
        }
    }
    in.close();

    sort(fracs.begin(), fracs.end(), [](const Fraction& a, const Fraction& b) {
        return cmpFrac(a, b) < 0;
    });

    ofstream out(outPath);
    if (!out.is_open()) { cerr << "Không thể mở file " << outPath << "\n"; return false; }
    out << "num,den\n";
    for (const auto& f : fracs) {
        out << f.num << "," << f.den << "\n";
    }
    out.close();
    return true;
}

int main() {
    if (!processAndSort("data/fractions_b3.csv", "output/sorted_b3.csv")) return 1;
    return 0;
}

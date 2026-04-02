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

struct Fraction { long long num; long long den; };

int cmpFrac(const Fraction& a, const Fraction& b) {
    int128 lhs = (int128)a.num * (int128)b.den;
    int128 rhs = (int128)b.num * (int128)a.den;
    if (lhs < rhs) return -1;
    if (lhs > rhs) return 1;
    return 0;
}

bool processFarey(const string& inPath, const string& outPath) {
    ifstream in(inPath);
    if (!in.is_open()) { cerr << "Không thể mở file " << inPath << "\n"; return false; }
    
    long long N;
    if (!(in >> N)) N = 0;
    in.close();

    vector<Fraction> farey;
    for (long long q = 1; q <= N; ++q) {
        for (long long p = 0; p <= q; ++p) {
            if (gcd(p, q) == 1) {
                farey.push_back({p, q});
            }
        }
    }

    sort(farey.begin(), farey.end(), [](const Fraction& a, const Fraction& b) {
        return cmpFrac(a, b) < 0;
    });

    ofstream out(outPath);
    if (!out.is_open()) { cerr << "Không mở được output\n"; return false; }
    out << "count=" << farey.size() << "\n";
    out << "num,den\n";
    for (const auto& f : farey) {
        out << f.num << "," << f.den << "\n";
    }
    out.close();

    return true;
}

int main() {
    if (!processFarey("data/config_b10.txt", "output/farey_b10.csv")) return 1;
    return 0;
}

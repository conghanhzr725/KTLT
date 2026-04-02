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

Fraction subFrac(const Fraction& a, const Fraction& b) {
    Fraction res = {a.num * b.den - b.num * a.den, a.den * b.den};
    normalize(res); return res;
}

Fraction mulFrac(const Fraction& a, const Fraction& b) {
    Fraction res = {a.num * b.num, a.den * b.den};
    normalize(res); return res;
}

Fraction divFrac(const Fraction& a, const Fraction& b) {
    Fraction res = {a.num * b.den, a.den * b.num};
    normalize(res); return res;
}

int main() {
    ifstream in("data/fractions_b10.csv");
    vector<Fraction> data;
    string line;
    if (in.is_open()) {
        if (getline(in, line)) {} // skip header
        while (getline(in, line)) {
            stringstream ss(line);
            string ns, ds;
            if (getline(ss, ns, ',') && getline(ss, ds)) {
                try {
                    Fraction f = {stoll(ns), stoll(ds)};
                    if (normalize(f)) data.push_back(f);
                } catch(...) {}
            }
        }
        in.close();
    }

    int n = data.size();
    if (n == 0) {
        ofstream out("output/stats_b10.csv");
        out << "EMPTY\n";
        out.close();
        return 0;
    }

    Fraction sum = {0, 1};
    for (const auto& f : data) sum = addFrac(sum, f);

    Fraction mean = divFrac(sum, {n, 1});

    Fraction varSum = {0, 1};
    for (const auto& f : data) {
        Fraction diff = subFrac(f, mean);
        varSum = addFrac(varSum, mulFrac(diff, diff));
    }
    
    Fraction variance = divFrac(varSum, {n, 1});

    ofstream out("output/stats_b10.csv");
    out << "stat,num,den\n";
    out << "sum," << sum.num << "," << sum.den << "\n";
    out << "mean," << mean.num << "," << mean.den << "\n";
    out << "variance," << variance.num << "," << variance.den << "\n";
    out.close();

    return 0;
}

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

bool processFractions(const string& inPath, const string& outPath) {
    ifstream in(inPath);
    if (!in.is_open()) { cerr << "Không thể mở file " << inPath << "\n"; return false; }
    
    ofstream out(outPath);
    if (!out.is_open()) { cerr << "Không thể mở file " << outPath << "\n"; return false; }

    string line;
    if (getline(in, line)) {
        out << "num,den\n";
    }

    int totalValid = 0;
    int integerCount = 0;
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
                    totalValid++;
                    if (f.den == 1) {
                        integerCount++;
                        out << f.num << "," << f.den << "\n";
                    }
                }
            } catch (...) {}
        }
    }
    in.close();
    out.close();
    
    cout << "total_valid=" << totalValid << " / is_integer_count=" << integerCount << "\n";
    
    return true;
}

int main() {
    if (!processFractions("data/fractions_b9.csv", "output/integers_b9.csv")) return 1;
    return 0;
}

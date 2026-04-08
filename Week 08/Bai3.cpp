#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <cmath>

using namespace std;

struct Poly {
    string id;
    int deg;
    vector<double> a;
};

bool readPolyLine(const string& line, Poly& p) {
    if (line.empty()) return false;
    stringstream ss(line);
    string token;
    if (!getline(ss, token, ',')) return false; p.id = token;
    if (!getline(ss, token, ',')) return false;
    try { p.deg = stoi(token); } catch (...) { return false; }
    if (p.deg < 0) return false;
    p.a.assign(p.deg + 1, 0.0);
    for (int i = 0; i <= p.deg; ++i) {
        if (getline(ss, token, ',')) {
            try { p.a[i] = stod(token); } catch (...) { p.a[i] = 0.0; }
        }
    }
    return true;
}

void getStats(const Poly& p, double& max_abs, double& min_abs, int& zero_count) {
    max_abs = -1;
    min_abs = 1e18;
    zero_count = 0;
    for (double v : p.a) {
        double av = fabs(v);
        if (av > max_abs) max_abs = av;
        if (av < min_abs) min_abs = av;
        if (av == 0) zero_count++;
    }
    if (p.a.empty()) { max_abs = 0; min_abs = 0; }
}

bool processStats(const string& inPath, const string& outPath) {
    ifstream in(inPath);
    if (!in.is_open()) { cerr << "Không mở được file\n"; return false; }
    ofstream out(outPath);
    if (!out.is_open()) { cerr << "Không mở được file output\n"; return false; }

    string line;
    if (getline(in, line)) { out << "id,degree,max_abs,min_abs,zero_count\n"; }

    while (getline(in, line)) {
        if (line.empty()) continue;
        Poly p;
        if (readPolyLine(line, p)) {
            double maxa, mina; int zc;
            getStats(p, maxa, mina, zc);
            out << p.id << "," << p.deg << "," << maxa << "," << mina << "," << zc << "\n";
        }
    }
    
    in.close(); out.close();
    return true;
}

int main() {
    processStats("data/polynomials_b3.csv", "output/stats_b3.csv");
    return 0;
}

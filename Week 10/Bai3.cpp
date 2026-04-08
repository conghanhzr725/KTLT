#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>

using namespace std;

struct Poly { string id; int deg; vector<double> a; };

void readPoly(const string& path, vector<Poly>& polys, int& invalid) {
    ifstream in(path); invalid = 0;
    if (!in.is_open()) return;
    string line; if (getline(in, line)) {}
    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line); string t; Poly p;
        if (!getline(ss, t, ',')) { invalid++; continue; } p.id = t;
        if (!getline(ss, t, ',')) { invalid++; continue; }
        try { p.deg = stoi(t); } catch(...) { p.deg = -1; }
        if (p.deg < 0) { invalid++; continue; }
        p.a.assign(p.deg + 1, 0.0);
        for (int i=0; i<=p.deg; ++i) {
            if (getline(ss, t, ',')) { try { p.a[i] = stod(t); } catch(...) {} }
        }
        polys.push_back(p);
    }
    in.close();
}

void readX(const string& path, vector<double>& xs) {
    ifstream in(path);
    if (!in.is_open()) return;
    string line; if (getline(in, line)) {}
    while (getline(in, line)) {
        if (line.empty()) continue;
        try { xs.push_back(stod(line)); } catch(...) {}
    }
    in.close();
}

double evalHorner(const vector<double>& a, double x) {
    if (a.empty()) return 0.0;
    double res = a.back();
    for (int i = (int)a.size() - 2; i >= 0; --i) res = res * x + a[i];
    return res;
}

void writeReport(const string& path, const vector<Poly>& polys, const vector<double>& xs, int invalid) {
    ofstream out(path);
    if (!out.is_open()) return;
    out << "id,x,P(x)\n";
    out << fixed << setprecision(6);
    for (const auto& p : polys) {
        for (double x : xs) {
            out << p.id << "," << x << "," << evalHorner(p.a, x) << "\n";
        }
    }
    out << "===\nvalid=" << polys.size() << "\ninvalid=" << invalid << "\n";
    out.close();
}

int main() {
    vector<Poly> polys; int invalid;
    vector<double> xs;
    readPoly("data/polynomials_b3.csv", polys, invalid);
    readX("data/x_values_b3.csv", xs);
    writeReport("output/report_b3.csv", polys, xs, invalid);
    return 0;
}

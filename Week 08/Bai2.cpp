#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>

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

double evalHorner(const vector<double>& a, double x) {
    if (a.empty()) return 0.0;
    double res = a.back();
    for (int i = (int)a.size() - 2; i >= 0; --i) {
        res = res * x + a[i];
    }
    return res;
}

bool readPolys(const string& path, vector<Poly>& polys, int& invalid) {
    ifstream in(path);
    if (!in.is_open()) { cerr << "Không mở được file " << path << "\n"; return false; }
    string line;
    if (getline(in, line)) {}
    while (getline(in, line)) {
        if (line.empty()) continue;
        Poly p;
        if (readPolyLine(line, p)) polys.push_back(p); else invalid++;
    }
    in.close();
    return true;
}

bool readXVals(const string& path, vector<double>& x_vals) {
    ifstream in(path);
    if (!in.is_open()) { cerr << "Không mở được file " << path << "\n"; return false; }
    string line;
    if (getline(in, line)) {}
    while (getline(in, line)) {
        if (line.empty()) continue;
        try { double x = stod(line); x_vals.push_back(x); } catch(...) {}
    }
    in.close();
    return true;
}

bool writeReport(const string& path, const vector<Poly>& polys, const vector<double>& xs, int invalid) {
    ofstream out(path);
    if (!out.is_open()) { cerr << "Lỗi mở file " << path << "\n"; return false; }
    out << "id,x,P(x)\n";
    out << fixed << setprecision(6);
    for (const auto& p : polys) {
        for (double x : xs) {
            double px = evalHorner(p.a, x);
            out << p.id << "," << x << "," << px << "\n";
        }
    }
    out << "===\n";
    out << "valid_count=" << polys.size() << "\n";
    out << "invalid_count=" << invalid << "\n";
    out.close();
    return true;
}

int main() {
    vector<Poly> polys;
    int invalid = 0;
    readPolys("data/polynomials_b2.csv", polys, invalid);
    
    vector<double> xs;
    readXVals("data/x_values_b2.csv", xs);
    
    writeReport("output/report_b2.csv", polys, xs, invalid);
    return 0;
}

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>

using namespace std;

struct Poly { string id; int deg; vector<double> a; };

bool readPolyLine(const string& line, Poly& p) {
    if (line.empty()) return false;
    stringstream ss(line); string token;
    if (!getline(ss, token, ',')) return false; p.id = token;
    if (!getline(ss, token, ',')) return false;
    try { p.deg = stoi(token); } catch (...) { return false; }
    if (p.deg < 0) return false;
    p.a.assign(p.deg + 1, 0.0);
    for (int i = 0; i <= p.deg; ++i) {
        if (getline(ss, token, ',')) { try { p.a[i] = stod(token); } catch (...) { p.a[i] = 0.0; } }
    }
    return true;
}

double evalHorner(const vector<double>& a, double x) {
    if (a.empty()) return 0.0;
    double res = a.back();
    for (int i = (int)a.size() - 2; i >= 0; --i) res = res * x + a[i];
    return res;
}

Poly derivate(const Poly& p) {
    Poly dp;
    dp.id = p.id;
    if (p.deg == 0) { dp.deg = 0; dp.a = {0.0}; return dp; }
    dp.deg = p.deg - 1;
    dp.a.assign(dp.deg + 1, 0.0);
    for (int i = 1; i <= p.deg; ++i) dp.a[i - 1] = p.a[i] * i;
    return dp;
}

int main() {
    ifstream in("data/polynomials_b6.csv");
    if (!in.is_open()) return 1;
    
    vector<Poly> polys; string line;
    if (getline(in, line)) {}
    while (getline(in, line)) {
        Poly p; if (readPolyLine(line, p)) polys.push_back(p);
    }
    in.close();

    ifstream inX("data/x_values_b6.csv");
    vector<double> xs;
    if (inX.is_open()) {
        if (getline(inX, line)) {}
        while (getline(inX, line)) { try { xs.push_back(stod(line)); } catch(...) {} }
        inX.close();
    }

    ofstream out("output/deriv_report_b6.csv");
    out << "id,x,P(x),P'(x)\n";
    out << fixed << setprecision(6);
    for (const auto& p : polys) {
        Poly dp = derivate(p);
        for (double x : xs) {
            out << p.id << "," << x << "," << evalHorner(p.a, x) << "," << evalHorner(dp.a, x) << "\n";
        }
    }
    out.close();
    return 0;
}

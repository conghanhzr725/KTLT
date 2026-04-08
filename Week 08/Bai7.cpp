#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>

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

void findIntRoots(const Poly& p, int L, int R, vector<int>& roots) {
    for (int x = L; x <= R; ++x) {
        if (evalHorner(p.a, x) == 0.0) {
            roots.push_back(x);
        }
    }
}

int main() {
    ifstream in("data/polynomials_b7.csv");
    if (!in.is_open()) return 1;
    
    ofstream out("output/roots_b7.csv");
    out << "id,roots\n";
    
    string line;
    if (getline(in, line)) {}
    while (getline(in, line)) {
        Poly p; if (readPolyLine(line, p)) {
            vector<int> roots;
            findIntRoots(p, -50, 50, roots);
            out << p.id << ",";
            if (roots.empty()) {
                out << "NONE\n";
            } else {
                for (size_t i = 0; i < roots.size(); ++i) {
                    out << roots[i] << (i + 1 == roots.size() ? "" : ";");
                }
                out << "\n";
            }
        }
    }
    out.close();
    in.close();
    return 0;
}

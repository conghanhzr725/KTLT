#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>

using namespace std;

double evalHorner(const vector<double>& a, double x) {
    if (a.empty()) return 0;
    double res = a.back();
    for (int i = (int)a.size() - 2; i >= 0; --i) {
        res = res * x + a[i];
    }
    return res;
}

bool readPolynomial(const string& path, vector<double>& coeffs) {
    ifstream pFile(path);
    if (!pFile.is_open()) { cerr << "Không thể mở file poly\n"; return false; }
    string line;
    getline(pFile, line);
    pFile.close();
    
    stringstream ss(line);
    string token;
    getline(ss, token, ','); // skip degree
    while (getline(ss, token, ',')) {
        coeffs.push_back(stod(token));
    }
    return true;
}

bool readXValues(const string& path, vector<double>& x_vals) {
    ifstream xFile(path);
    if (!xFile.is_open()) { cerr << "Không thể mở file x values\n"; return false; }
    string line;
    while (getline(xFile, line)) {
        if (!line.empty()) x_vals.push_back(stod(line));
    }
    xFile.close();
    return true;
}

bool writeEvaluations(const string& path, const vector<double>& coeffs, const vector<double>& x_vals) {
    ofstream out(path);
    if (!out.is_open()) { cerr << "Không thể mở file output\n"; return false; }
    out << "x,P(x)\n";
    out << fixed << setprecision(6);
    for (double x : x_vals) {
        out << x << "," << evalHorner(coeffs, x) << "\n";
    }
    out.close();
    return true;
}

int main() {
    vector<double> coeffs;
    if (!readPolynomial("data/poly_b3.csv", coeffs)) return 1;
    
    vector<double> x_vals;
    if (!readXValues("data/x_values_b3.csv", x_vals)) return 1;
    
    if (!writeEvaluations("output/output_b3.csv", coeffs, x_vals)) return 1;
    
    return 0;
}

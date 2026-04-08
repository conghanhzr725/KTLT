#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>

using namespace std;

vector<double> computeDerivCoeffs(const vector<double>& a) {
    vector<double> deriv;
    for (size_t i = 1; i < a.size(); ++i) {
        deriv.push_back(i * a[i]);
    }
    if (deriv.empty()) deriv.push_back(0); // Constant -> 0
    return deriv;
}

double evalHorner(const vector<double>& a, double x) {
    if (a.empty()) return 0;
    double res = a.back();
    for (int i = (int)a.size() - 2; i >= 0; --i) {
        res = res * x + a[i];
    }
    return res;
}

bool readPolynomial(const string& path, int& degree, vector<double>& coeffs) {
    ifstream pFile(path);
    if (!pFile.is_open()) { cerr << "Không thể mở file poly\n"; return false; }
    string line;
    getline(pFile, line);
    pFile.close();
    
    stringstream ss(line);
    string token;
    getline(ss, token, ',');
    degree = stoi(token);
    while (getline(ss, token, ',')) coeffs.push_back(stod(token));
    return true;
}

bool writeDerivative(const string& path, int old_deg, const vector<double>& deriv) {
    ofstream dFile(path);
    if (!dFile.is_open()) { cerr << "Lỗi ghi output " << path << endl; return false; }
    int d_deg = (old_deg == 0) ? 0 : old_deg - 1;
    dFile << d_deg;
    for (double c : deriv) dFile << "," << c;
    dFile << "\n";
    dFile.close();
    return true;
}

bool readXValues(const string& path, vector<double>& x_vals) {
    ifstream xFile(path);
    if (!xFile.is_open()) return false;
    string line;
    while (getline(xFile, line)) {
        if (!line.empty()) x_vals.push_back(stod(line));
    }
    xFile.close();
    return true;
}

bool writeEvaluations(const string& path, const vector<double>& deriv, const vector<double>& x_vals) {
    ofstream out(path);
    if (!out.is_open()) return false;
    out << "x,P'(x)\n";
    out << fixed << setprecision(6);
    for (double x : x_vals) {
        out << x << "," << evalHorner(deriv, x) << "\n";
    }
    out.close();
    return true;
}

int main() {
    int degree;
    vector<double> coeffs;
    if (!readPolynomial("data/poly_b3.csv", degree, coeffs)) return 1;
    
    vector<double> deriv = computeDerivCoeffs(coeffs);
    if (!writeDerivative("output/derivative_b5.csv", degree, deriv)) return 1;
    
    vector<double> x_vals;
    if (!readXValues("data/x_values_b3.csv", x_vals)) return 1;
    
    if (!writeEvaluations("output/output_b5.csv", deriv, x_vals)) return 1;
    
    return 0;
}

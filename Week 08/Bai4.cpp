#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>

using namespace std;

struct Poly {
    string id;
    int deg;
    vector<double> a;
};

void parseTokens(const string& line, vector<string>& tokens) {
    stringstream ss(line);
    string token;
    while (getline(ss, token, ',')) tokens.push_back(token);
}

bool buildPolyFromTokens(const vector<string>& tokens, int start_idx, Poly& p) {
    if (start_idx + + 1 >= (int)tokens.size()) return false;
    p.id = tokens[start_idx];
    try { p.deg = stoi(tokens[start_idx + 1]); } catch (...) { return false; }
    if (p.deg < 0) return false;
    p.a.assign(p.deg + 1, 0.0);
    for (int i = 0; i <= p.deg; ++i) {
        if (start_idx + 2 + i < (int)tokens.size()) {
            try { p.a[i] = stod(tokens[start_idx + 2 + i]); } catch(...) { p.a[i] = 0.0; }
        }
    }
    return true;
}

Poly addPoly(const Poly& p, const Poly& q) {
    Poly res;
    res.id = p.id + "+" + q.id;
    res.deg = max(p.deg, q.deg);
    res.a.assign(res.deg + 1, 0.0);
    for (int i = 0; i <= p.deg; ++i) res.a[i] += p.a[i];
    for (int i = 0; i <= q.deg; ++i) res.a[i] += q.a[i];
    return res;
}

bool processAdd(const string& inPath, const string& outPath) {
    ifstream in(inPath);
    if (!in.is_open()) return false;
    ofstream out(outPath);
    if (!out.is_open()) return false;

    string line;
    if (getline(in, line)) out << "id,degree_sum,c0_cm\n";

    while (getline(in, line)) {
        if (line.empty()) continue;
        vector<string> tokens;
        parseTokens(line, tokens);
        Poly p1;
        if (buildPolyFromTokens(tokens, 0, p1)) {
            int next_idx = 2 + p1.deg + 1;
            Poly p2;
            if (buildPolyFromTokens(tokens, next_idx, p2)) {
                Poly sum = addPoly(p1, p2);
                out << sum.id << "," << sum.deg;
                for (double v : sum.a) out << "," << v;
                out << "\n";
            }
        }
    }
    
    in.close(); out.close();
    return true;
}

int main() {
    processAdd("data/poly_pairs_b4.csv", "output/sum_b4.csv");
    return 0;
}

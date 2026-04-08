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

bool readPolyLine(const string& line, Poly& p) {
    if (line.empty()) return false;
    stringstream ss(line);
    string token;
    
    if (!getline(ss, token, ',')) return false;
    p.id = token;
    
    if (!getline(ss, token, ',')) return false;
    try {
        p.deg = stoi(token);
    } catch (...) {
        return false;
    }
    if (p.deg < 0) return false;
    
    p.a.assign(p.deg + 1, 0.0);
    for (int i = 0; i <= p.deg; ++i) {
        if (getline(ss, token, ',')) {
            try { p.a[i] = stod(token); } catch (...) { p.a[i] = 0.0; }
        }
    }
    return true;
}

bool processPolys(const string& inPath, const string& outPath) {
    ifstream in(inPath);
    if (!in.is_open()) { cerr << "Không thể mở file " << inPath << "\n"; return false; }
    
    string line;
    if (getline(in, line)) {} 

    int valid = 0, invalid = 0, max_deg = -1;
    while (getline(in, line)) {
        if (line.empty()) continue;
        Poly p;
        if (readPolyLine(line, p)) {
            valid++;
            if (p.deg > max_deg) max_deg = p.deg;
        } else {
            invalid++;
        }
    }
    in.close();

    ofstream out(outPath);
    if (!out.is_open()) { cerr << "Không thể mở file " << outPath << "\n"; return false; }
    out << "valid=" << valid << " / invalid=" << invalid << " / max_degree=" << max_deg << "\n";
    out.close();
    return true;
}

int main() {
    processPolys("data/polynomials_b1.csv", "output/summary_b1.txt");
    return 0;
}

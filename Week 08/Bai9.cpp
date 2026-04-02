#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>

using namespace std;

struct Point { double x, y; };

double evalLagrange(const vector<Point>& pts, double xq) {
    double res = 0.0;
    int n = pts.size();
    for (int i = 0; i < n; ++i) {
        double term = pts[i].y;
        bool valid = true;
        for (int j = 0; j < n; ++j) {
            if (i != j) {
                if (pts[i].x == pts[j].x) { valid = false; break; } // Avoid div by zero
                term = term * (xq - pts[j].x) / (pts[i].x - pts[j].x);
            }
        }
        if (valid) res += term;
    }
    return res;
}

int main() {
    ifstream in("data/points_b9.csv");
    vector<Point> pts;
    string line;
    if (in.is_open()) {
        if (getline(in, line)) {}
        while (getline(in, line)) {
            stringstream ss(line);
            string xs, ys;
            if (getline(ss, xs, ',') && getline(ss, ys)) {
                try { pts.push_back({stod(xs), stod(ys)}); } catch(...) {}
            }
        }
        in.close();
    }

    ifstream inQ("data/query_b9.csv");
    vector<double> queries;
    if (inQ.is_open()) {
        if (getline(inQ, line)) {}
        while (getline(inQ, line)) {
            try { queries.push_back(stod(line)); } catch(...) {}
        }
        inQ.close();
    }

    ofstream out("output/result_b9.csv");
    out << "x_q,y_interpolated\n";
    out << fixed << setprecision(6);
    for (double xq : queries) {
        out << xq << "," << evalLagrange(pts, xq) << "\n";
    }
    out.close();

    return 0;
}

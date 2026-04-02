#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>

using namespace std;

bool readPoints(const string& path, vector<pair<double, double>>& pts) {
    ifstream pIn(path);
    if (!pIn.is_open()) { cerr << "Không thể mở file points\n"; return false; }
    string line;
    while(getline(pIn, line)) {
        stringstream ss(line);
        string t1, t2;
        if (getline(ss, t1, ',') && getline(ss, t2, ',')) {
            pts.push_back({stod(t1), stod(t2)});
        }
    }
    pIn.close();
    return true;
}

bool readQueries(const string& path, vector<double>& queries) {
    ifstream qIn(path);
    if (!qIn.is_open()) { cerr << "Không thể mở file queries\n"; return false; }
    string line;
    while(getline(qIn, line)) {
        if (!line.empty()) queries.push_back(stod(line));
    }
    qIn.close();
    return true;
}

bool interpolateAndWrite(const string& outPath, const vector<pair<double, double>>& pts, const vector<double>& queries) {
    ofstream out(outPath);
    if (!out.is_open()) { cerr << "Không thể mở file output\n"; return false; }
    
    out << "x_q,y_interp\n";
    out << fixed << setprecision(6);
    
    if (pts.empty()) {
        for(double x : queries) out << x << ",OUT_OF_RANGE\n";
        out.close();
        return true;
    }
    
    double x_min = pts.front().first;
    double x_max = pts.back().first;
    
    for (double x : queries) {
        if (x < x_min || x > x_max) {
            out << x << ",OUT_OF_RANGE\n";
            continue;
        }
        for (size_t i = 0; i < pts.size() - 1; ++i) {
            if (x >= pts[i].first && x <= pts[i+1].first) {
                double x0 = pts[i].first, y0 = pts[i].second;
                double x1 = pts[i+1].first, y1 = pts[i+1].second;
                double y = y0 + (x - x0) * (y1 - y0) / (x1 - x0);
                out << x << "," << y << "\n";
                break;
            }
        }
        if (x == pts.back().first && pts.size() == 1) {
            out << x << "," << pts.back().second << "\n";
        }
    }
    out.close();
    return true;
}

int main() {
    vector<pair<double, double>> pts;
    if (!readPoints("data/points_b10.csv", pts)) return 1;
    
    vector<double> queries;
    if (!readQueries("data/queries_b10.csv", queries)) return 1;
    
    if (!interpolateAndWrite("output/interpolated_b10.csv", pts, queries)) return 1;
    
    return 0;
}

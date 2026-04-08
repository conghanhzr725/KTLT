#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <cmath>
#include <iomanip>

using namespace std;

struct ColStat {
    string name;
    int count = 0, missing = 0;
    double min_val = 1e18, max_val = -1e18, sum = 0.0;
    vector<double> vals;
};

void parseHeader(const string& line, vector<ColStat>& cols) {
    stringstream ss(line); string t;
    bool first = true;
    while (getline(ss, t, ',')) {
        if (first) { first = false; continue; }
        ColStat c; c.name = t; cols.push_back(c);
    }
}

void parseData(const string& path, vector<ColStat>& cols) {
    ifstream in(path); if (!in.is_open()) return;
    string line;
    if (getline(in, line)) { parseHeader(line, cols); }
    
    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line); string t;
        if (getline(ss, t, ',')) { // id
            for (size_t i=0; i<cols.size(); ++i) {
                if (getline(ss, t, ',')) {
                    if (t=="NA"||t=="NaN"||t.empty()) cols[i].missing++;
                    else {
                        try {
                            double v = stod(t);
                            cols[i].count++; cols[i].sum+=v;
                            if (v < cols[i].min_val) cols[i].min_val = v;
                            if (v > cols[i].max_val) cols[i].max_val = v;
                            cols[i].vals.push_back(v);
                        } catch(...) { cols[i].missing++; }
                    }
                } else { cols[i].missing++; }
            }
        }
    }
    in.close();
}

void computeAndWriteDashboard(const string& path, const vector<ColStat>& cols) {
    ofstream out(path); if (!out.is_open()) return;
    out << "col_name,count,missing,min,max,mean,std\n";
    out << fixed << setprecision(6);
    
    for (const auto& c : cols) {
        double mean = c.count > 0 ? c.sum / c.count : 0.0;
        double std_dev = 0.0;
        if (c.count > 1) {
            double sq_sum = 0;
            for (double v : c.vals) sq_sum += (v - mean) * (v - mean);
            std_dev = sqrt(sq_sum / (c.count - 1));
        }
        
        out << c.name << "," << c.count << "," << c.missing << ",";
        if (c.count == 0) out << "NA,NA,NA,NA\n";
        else out << c.min_val << "," << c.max_val << "," << mean << "," << std_dev << "\n";
    }
    out.close();
}

int main() {
    vector<ColStat> cols;
    parseData("data/data_b6.csv", cols);
    computeAndWriteDashboard("output/dashboard_b6.csv", cols);
    return 0;
}

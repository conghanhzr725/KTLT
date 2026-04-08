#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <cmath>

using namespace std;

int main() {
    ifstream in("data/array.txt");
    if (!in.is_open()) { cerr << "Không thể mở file mảng\n"; return 1; }
    int n;
    vector<double> a;
    if (in >> n) {
        double v;
        for (int i=0; i<n && in>>v; ++i) a.push_back(v);
    }
    in.close();

    ifstream cIn("data/config_k.txt");
    if (!cIn.is_open()) { cerr << "Không thể mở file config\n"; return 1; }
    int k;
    if (!(cIn >> k)) k = 1;
    cIn.close();

    ofstream out("output/rolling_std_b6.csv");
    if (!out.is_open()) { cerr << "Không thể mở file output\n"; return 1; }

    out << "i,std_i\n";
    if (k > (int)a.size() || k <= 0) {
        
    } else if (k == 1) {
        out << fixed << setprecision(6);
        for(size_t i=0; i<a.size(); ++i) out << i << ",0.000000\n";
    } else {
        double sum = 0, sum_sq = 0;
        for (int i=0; i<k; ++i) {
            sum += a[i];
            sum_sq += a[i] * a[i];
        }
        
        out << fixed << setprecision(6);
        double var = (sum_sq - (sum * sum) / k) / k;
        if (var < 0) var = 0;
        out << 0 << "," << sqrt(var) << "\n";
        
        for (int i=k; i<(int)a.size(); ++i) {
            sum += a[i] - a[i-k];
            sum_sq += a[i]*a[i] - a[i-k]*a[i-k];
            var = (sum_sq - (sum * sum) / k) / k;
            if (var < 0) var = 0;
            out << (i - k + 1) << "," << sqrt(var) << "\n";
        }
    }
    out.close();
    return 0;
}

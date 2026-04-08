#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>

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

    ofstream out("output/rolling_b2.csv");
    if (!out.is_open()) { cerr << "Không thể mở file output\n"; return 1; }

    out << "i,mean_i\n";
    if (k > (int)a.size() || k <= 0) {
        
    } else {
        double sum = 0;
        for (int i=0; i<k; ++i) sum += a[i];
        
        out << fixed << setprecision(6);
        out << 0 << "," << sum / k << "\n";
        
        for (int i=k; i<(int)a.size(); ++i) {
            sum += a[i] - a[i-k];
            out << (i - k + 1) << "," << sum / k << "\n";
        }
    }
    out.close();
    return 0;
}

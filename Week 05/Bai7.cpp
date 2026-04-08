#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

int main() {
    ifstream in("data/array.txt");
    if (!in.is_open()) { cerr << "Không thể mở file mảng\n"; return 1; }
    int n;
    vector<long long> a;
    if (in >> n) {
        long long v;
        for (int i=0; i<n && in>>v; ++i) a.push_back(v);
    }
    in.close();

    ofstream out("output/output_b7.txt");
    if (!out.is_open()) { cerr << "Không thể mở file output\n"; return 1; }

    if (a.empty()) {
        out << "max_len=0 / l=-1 / r=-1\n";
    } else {
        int max_len = 0;
        int best_l = -1, best_r = -1;
        int current_len = 0;
        int current_l = -1;
        
        for (int i = 0; i < (int)a.size(); ++i) {
            if (a[i] >= 0) {
                if (current_len == 0) current_l = i;
                current_len++;
                if (current_len > max_len) {
                    max_len = current_len;
                    best_l = current_l;
                    best_r = i;
                }
            } else {
                current_len = 0;
            }
        }
        
        out << "max_len=" << max_len << " / l=" << best_l << " / r=" << best_r << "\n";
    }
    out.close();
    return 0;
}

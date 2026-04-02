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

    ofstream out("output/output_b9.txt");
    if (!out.is_open()) { cerr << "Không thể mở file output\n"; return 1; }

    if (a.empty()) {
        out << "max_len=0 / l=-1 / r=-1\n";
    } else {
        int max_len = 1;
        int best_l = 0, best_r = 0;
        int current_len = 1;
        int current_l = 0;
        
        for (size_t i = 1; i < a.size(); ++i) {
            if (a[i] >= a[i-1]) {
                current_len++;
            } else {
                current_len = 1;
                current_l = i;
            }
            if (current_len > max_len) {
                max_len = current_len;
                best_l = current_l;
                best_r = i;
            }
        }
        
        out << "max_len=" << max_len << " / l=" << best_l << " / r=" << best_r << "\n";
    }
    out.close();
    return 0;
}

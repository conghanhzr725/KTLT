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

    ifstream cIn("data/config_S.txt");
    if (!cIn.is_open()) { cerr << "Không thể mở file config\n"; return 1; }
    long long S;
    if (!(cIn >> S)) S = 0;
    cIn.close();

    ofstream out("output/output_b3.txt");
    if (!out.is_open()) { cerr << "Không thể mở file output\n"; return 1; }

    if (a.empty()) {
        out << "max_len=0 / l=-1 / r=-1\n";
    } else {
        int left = 0;
        long long sum = 0;
        int max_len = -1;
        int best_l = -1, best_r = -1;

        for (int right = 0; right < (int)a.size(); ++right) {
            sum += a[right];
            while (sum > S && left <= right) {
                sum -= a[left];
                left++;
            }
            if (sum <= S) {
                int len = right - left + 1;
                if (len > max_len) {
                    max_len = len;
                    best_l = left;
                    best_r = right;
                }
            }
        }
        
        if (max_len == -1) out << "max_len=0 / l=-1 / r=-1\n"; 
        else out << "max_len=" << max_len << " / l=" << best_l << " / r=" << best_r << "\n";
    }
    out.close();
    return 0;
}

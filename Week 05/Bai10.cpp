#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_map>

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

    ifstream cIn("data/config_k_b10.txt");
    if (!cIn.is_open()) { cerr << "Không thể mở file config\n"; return 1; }
    int K;
    if (!(cIn >> K)) K = 1;
    cIn.close();

    ofstream out("output/output_b10.txt");
    if (!out.is_open()) { cerr << "Không thể mở file output\n"; return 1; }

    if (a.empty() || K <= 0) {
        out << "IMPOSSIBLE\n";
    } else {
        unordered_map<long long, int> freq;
        int diff_count = 0;
        int min_len = a.size() + 1;
        int best_l = -1, best_r = -1;
        int left = 0;

        for (int right = 0; right < (int)a.size(); ++right) {
            long long val = a[right];
            if (freq[val] == 0) diff_count++;
            freq[val]++;
            
            while (diff_count >= K) {
                int len = right - left + 1;
                if (len < min_len) {
                    min_len = len;
                    best_l = left;
                    best_r = right;
                }
                
                long long left_val = a[left];
                freq[left_val]--;
                if (freq[left_val] == 0) diff_count--;
                left++;
            }
        }
        
        if (min_len > (int)a.size()) out << "IMPOSSIBLE\n";
        else out << "len=" << min_len << " / l=" << best_l << " / r=" << best_r << "\n";
    }
    out.close();
    return 0;
}

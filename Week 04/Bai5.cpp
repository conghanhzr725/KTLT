#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ifstream in("data/array.txt");
    if (!in.is_open()) { cerr << "Không thể mở file\n"; return 1; }
    int n;
    vector<int> a;
    if (in >> n) {
        int v;
        for (int i=0; i<n && in>>v; ++i) a.push_back(v);
    }
    in.close();

    ofstream out("output/output_b5.txt");
    if (!out.is_open()) { cerr << "Không thể mở file output\n"; return 1; }

    if (a.empty()) out << "lis_len=0 / indices=\n";
    else {
        vector<int> dp(a.size(), 1);
        vector<int> parent(a.size(), -1);
        int max_lis = 1, best_end = 0;
        
        for (size_t i = 1; i < a.size(); ++i) {
            for (size_t j = 0; j < i; ++j) {
                if (a[j] < a[i]) {
                    if (dp[j] + 1 > dp[i]) {
                        dp[i] = dp[j] + 1;
                        parent[i] = j;
                    }
                }
            }
            if (dp[i] > max_lis) {
                max_lis = dp[i];
                best_end = i;
            } else if (dp[i] == max_lis && i < best_end) { 
                best_end = i;
            }
        }
        
        vector<int> indices;
        int curr = best_end;
        while (curr != -1) {
            indices.push_back(curr);
            curr = parent[curr];
        }
        reverse(indices.begin(), indices.end());
        
        out << "lis_len=" << max_lis << " / indices=";
        for (int idx : indices) out << idx << " ";
        out << "\n";
    }
    out.close();
    return 0;
}

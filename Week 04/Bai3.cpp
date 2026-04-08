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

    ofstream out("output/output_b3.txt");
    if (!out.is_open()) { cerr << "Không thể mở file output\n"; return 1; }

    if (a.empty()) out << "lis_len=0\n";
    else {
        vector<int> dp(a.size(), 1);
        int max_lis = 1;
        for (size_t i = 1; i < a.size(); ++i) {
            for (size_t j = 0; j < i; ++j) {
                if (a[j] < a[i]) {
                    dp[i] = max(dp[i], dp[j] + 1);
                }
            }
            max_lis = max(max_lis, dp[i]);
        }
        out << "lis_len=" << max_lis << "\n";
    }
    out.close();
    return 0;
}

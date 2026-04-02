#include <iostream>
#include <fstream>
#include <vector>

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

    ifstream cIn("data/config_b10.txt");
    if (!cIn.is_open()) { cerr << "Không thể mở file config\n"; return 1; }
    int L;
    if (!(cIn >> L)) L = 1;
    cIn.close();

    ofstream out("output/output_b10.txt");
    if (!out.is_open()) { cerr << "Không thể mở file output\n"; return 1; }

    if (L <= 0 || L > (int)a.size() || a.empty()) {
        out << "count=0\n";
    } else {
        vector<vector<long long>> dp(a.size(), vector<long long>(L + 1, 0));
        
        for (size_t i = 0; i < a.size(); ++i) dp[i][1] = 1;

        for (int l = 2; l <= L; ++l) {
            for (size_t i = 0; i < a.size(); ++i) {
                for (size_t j = 0; j < i; ++j) {
                    if (a[j] < a[i]) {
                        dp[i][l] += dp[j][l-1];
                    }
                }
            }
        }

        long long total_count = 0;
        for (size_t i = 0; i < a.size(); ++i) {
            total_count += dp[i][L];
        }

        out << "count=" << total_count << "\n";
    }
    out.close();
    return 0;
}

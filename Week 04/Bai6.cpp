#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

int main() {
    ifstream in("data/array.txt");
    if (!in.is_open()) { cerr << "Không thể mở file\n"; return 1; }
    int n;
    vector<long long> a;
    if (in >> n) {
        long long v;
        for (int i=0; i<n && in>>v; ++i) a.push_back(v);
    }
    in.close();

    ifstream cIn("data/config_b6.txt");
    if (!cIn.is_open()) { cerr << "Không thể mở file config\n"; return 1; }
    int k;
    if (!(cIn >> k)) k = 1;
    cIn.close();

    ofstream out("output/output_b6.txt");
    if (!out.is_open()) { cerr << "Không thể mở file output\n"; return 1; }

    if (k > (int)a.size() || k <= 0) {
        out << "IMPOSSIBLE\n";
    } else {
        long long current_sum = 0;
        for (int i=0; i<k; ++i) current_sum += a[i];
        long long max_sum = current_sum;
        int best_l = 0, best_r = k - 1;

        for (int i=k; i<(int)a.size(); ++i) {
            current_sum += a[i] - a[i-k];
            if (current_sum > max_sum) {
                max_sum = current_sum;
                best_l = i - k + 1;
                best_r = i;
            }
        }
        out << "max_sum=" << max_sum << " / l=" << best_l << " / r=" << best_r << "\n";
    }
    out.close();
    return 0;
}

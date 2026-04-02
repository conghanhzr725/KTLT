#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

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

    ofstream out("output/output_b9.txt");
    if (!out.is_open()) { cerr << "Không thể mở file output\n"; return 1; }

    if (a.empty()) {
        out << "Rỗng\n";
    } else {
        long long max_kadane = a[0], max_ending = a[0];
        long long min_kadane = a[0], min_ending = a[0];
        long long total_sum = a[0];

        for (size_t i = 1; i < a.size(); ++i) {
            total_sum += a[i];
            max_ending = max(a[i], max_ending + a[i]);
            max_kadane = max(max_kadane, max_ending);
            
            min_ending = min(a[i], min_ending + a[i]);
            min_kadane = min(min_kadane, min_ending);
        }

        long long max_circular;
        if (max_kadane < 0) { 
            max_circular = max_kadane;
        } else {
            max_circular = max(max_kadane, total_sum - min_kadane);
        }

        out << "max_circular=" << max_circular << "\n";
    }
    out.close();
    return 0;
}

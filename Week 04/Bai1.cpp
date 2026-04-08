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

    ofstream out("output/output_b1.txt");
    if (!out.is_open()) { cerr << "Không thể mở file output\n"; return 1; }

    if (a.empty()) out << "Rỗng\n";
    else {
        long long bestEnding = a[0];
        long long bestSoFar = a[0];
        for (size_t i = 1; i < a.size(); ++i) {
            bestEnding = max(a[i], bestEnding + a[i]);
            bestSoFar = max(bestSoFar, bestEnding);
        }
        out << "max_sum=" << bestSoFar << "\n";
    }
    out.close();
    return 0;
}

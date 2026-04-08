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

    ofstream out("output/output_b2.txt");
    if (!out.is_open()) { cerr << "Không thể mở file output\n"; return 1; }

    if (a.empty()) out << "Rỗng\n";
    else {
        long long bestEnding = a[0], bestSoFar = a[0];
        int start = 0, bestL = 0, bestR = 0;
        
        for (size_t i = 1; i < a.size(); ++i) {
            if (a[i] > bestEnding + a[i]) {
                bestEnding = a[i];
                start = i;
            } else {
                bestEnding = bestEnding + a[i];
            }
            
            if (bestEnding > bestSoFar) {
                bestSoFar = bestEnding;
                bestL = start;
                bestR = i;
            } else if (bestEnding == bestSoFar && start < bestL) {
                bestL = start;
                bestR = i;
            }
        }
        out << "max_sum=" << bestSoFar << " / l=" << bestL << " / r=" << bestR << "\n";
    }
    out.close();
    return 0;
}

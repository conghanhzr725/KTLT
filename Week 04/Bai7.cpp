#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ifstream in("data/multi_test.txt");
    if (!in.is_open()) { cerr << "Không thể mở file \n"; return 1; }
    
    ofstream out("output/output_b7.txt");
    if (!out.is_open()) { cerr << "Không thể mở file output\n"; return 1; }

    int t;
    if (in >> t) {
        while (t--) {
            int n;
            if (!(in >> n)) break;
            if (n == 0) {
                out << "EMPTY\n";
                continue;
            }
            long long bestEnding, bestSoFar;
            long long v;
            in >> v;
            bestEnding = v;
            bestSoFar = v;
            for (int i=1; i<n; ++i) {
                in >> v;
                bestEnding = max(v, bestEnding + v);
                bestSoFar = max(bestSoFar, bestEnding);
            }
            out << bestSoFar << "\n";
        }
    }
    in.close();
    out.close();
    return 0;
}

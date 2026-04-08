#include <iostream>
#include <fstream>
#include <vector>
#include <deque>

using namespace std;

int main() {
    ifstream in("data/array.txt");
    if (!in.is_open()) { cerr << "Không thể mở file mảng\n"; return 1; }
    int n;
    vector<double> a;
    if (in >> n) {
        double v;
        for (int i=0; i<n && in>>v; ++i) a.push_back(v);
    }
    in.close();

    ifstream cIn("data/config_k.txt");
    if (!cIn.is_open()) { cerr << "Không thể mở file config\n"; return 1; }
    int k;
    if (!(cIn >> k)) k = 1;
    cIn.close();

    ofstream out("output/rolling_max_b4.csv");
    if (!out.is_open()) { cerr << "Không thể mở file output\n"; return 1; }

    out << "i,max_i\n";
    if (k <= (int)a.size() && k > 0) {
        deque<int> dq;
        for (int i = 0; i < k; ++i) {
            while (!dq.empty() && a[i] >= a[dq.back()]) dq.pop_back();
            dq.push_back(i);
        }
        out << 0 << "," << a[dq.front()] << "\n";
        
        for (int i = k; i < (int)a.size(); ++i) {
            if (!dq.empty() && dq.front() <= i - k) dq.pop_front();
            while (!dq.empty() && a[i] >= a[dq.back()]) dq.pop_back();
            dq.push_back(i);
            out << (i - k + 1) << "," << a[dq.front()] << "\n";
        }
    }
    out.close();
    return 0;
}

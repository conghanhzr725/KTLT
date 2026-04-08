#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

bool readArray(const string& path, vector<long long>& a) {
    ifstream in(path);
    if (!in.is_open()) { cerr << "Không thể mở file mảng\n"; return false; }
    int n;
    if (in >> n) {
        long long v;
        for (int i=0; i<n && in>>v; ++i) a.push_back(v);
    }
    in.close();
    return true;
}

vector<long long> buildPrefix(const vector<long long>& a) {
    vector<long long> pre(a.size(), 0);
    if (!a.empty()) {
        pre[0] = a[0];
        for (size_t i = 1; i < a.size(); ++i) {
            pre[i] = pre[i-1] + a[i];
        }
    }
    return pre;
}

bool savePrefixSum(const string& path, const vector<long long>& a, const vector<long long>& pre) {
    ofstream out(path);
    if (!out.is_open()) { cerr << "Không thể mở file output\n"; return false; }
    if (a.empty()) {
        out << "Rỗng\n";
    } else {
        for (size_t i = 0; i < pre.size(); ++i) {
            out << i << ": " << pre[i] << "\n";
        }
    }
    out.close();
    return true;
}

int main() {
    vector<long long> a;
    if (!readArray("data/array.txt", a)) return 1;

    vector<long long> pre = buildPrefix(a);

    if (!savePrefixSum("output/prefix_b1.txt", a, pre)) return 1;
    
    return 0;
}

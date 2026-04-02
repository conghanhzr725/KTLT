#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

bool readArrayAndQueryCount(const string& path, vector<long long>& a, int& q, ifstream& in) {
    if (!in.is_open()) { cerr << "Không thể mở file dữ liệu\n"; return false; }
    int n;
    if (in >> n) {
        long long v;
        for (int i=0; i<n && in>>v; ++i) a.push_back(v);
    }
    if (!(in >> q)) q = 0;
    return true;
}

void buildPrefix(const vector<long long>& a, vector<long long>& pre) {
    if (a.empty()) return;
    pre.assign(a.size(), 0);
    pre[0] = a[0];
    for (size_t i = 1; i < a.size(); ++i) pre[i] = pre[i-1] + a[i];
}

bool processQueries(const string& outPath, ifstream& in, vector<long long>& a, vector<long long>& pre, int q) {
    ofstream out(outPath);
    if (!out.is_open()) { cerr << "Không thể mở file output\n"; return false; }
    int n = a.size();

    for (int i = 0; i < q; ++i) {
        char type;
        if (!(in >> type)) break;
        if (type == 'U') {
            int idx; long long val;
            in >> idx >> val;
            if (idx >= 0 && idx < n) {
                a[idx] = val;
                buildPrefix(a, pre);
            }
        } else if (type == 'Q') {
            int l, r;
            in >> l >> r;
            if (l < 0 || r >= n || l > r) {
                out << "INVALID\n";
            } else {
                long long ans = pre[r] - (l > 0 ? pre[l-1] : 0);
                out << ans << "\n";
            }
        }
    }
    out.close();
    return true;
}

int main() {
    ifstream in("data/array_b9.txt");
    vector<long long> a;
    int q;
    if (!readArrayAndQueryCount("data/array_b9.txt", a, q, in)) return 1;
    
    vector<long long> pre;
    buildPrefix(a, pre);

    if (!processQueries("output/output_b9.txt", in, a, pre, q)) return 1;

    in.close();
    return 0;
}

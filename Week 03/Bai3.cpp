#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

bool readArray(const string& path, vector<long long>& a) {
    ifstream inA(path);
    if (!inA.is_open()) { cerr << "Không thể mở file mảng\n"; return false; }
    int n;
    if (inA >> n) {
        long long v;
        for (int i=0; i<n && inA>>v; ++i) a.push_back(v);
    }
    inA.close();
    return true;
}

bool readQueries(const string& path, vector<pair<int, int>>& queries) {
    ifstream inQ(path);
    if (!inQ.is_open()) { cerr << "Không thể mở file queries\n"; return false; }
    int q;
    if (inQ >> q) {
        int l, r;
        for (int i=0; i<q && inQ>>l>>r; ++i) queries.push_back({l, r});
    }
    inQ.close();
    return true;
}

void buildPositivePrefix(const vector<long long>& a, vector<int>& pre) {
    pre.assign(a.size(), 0);
    if (a.empty()) return;
    
    vector<int> b(a.size(), 0);
    for (size_t i = 0; i < a.size(); ++i) {
        b[i] = (a[i] >= 0) ? 1 : 0;
        pre[i] = b[i] + (i > 0 ? pre[i-1] : 0);
    }
}

bool sumRange(const vector<int>& pre, int l, int r, int& ans) {
    int n = pre.size();
    if (l < 0 || r >= n || l > r) return false;
    ans = pre[r] - (l > 0 ? pre[l-1] : 0);
    return true;
}

bool processQueries(const string& outPath, const vector<int>& pre, const vector<pair<int, int>>& queries) {
    ofstream out(outPath);
    if (!out.is_open()) { cerr << "Không thể mở file output\n"; return false; }
    for (auto query : queries) {
        int ans;
        if (sumRange(pre, query.first, query.second, ans)) {
            out << ans << "\n";
        } else {
            out << "INVALID\n";
        }
    }
    out.close();
    return true;
}

int main() {
    vector<long long> a;
    if (!readArray("data/array.txt", a)) return 1;

    vector<int> pre;
    buildPositivePrefix(a, pre);

    vector<pair<int, int>> queries;
    if (!readQueries("data/queries.txt", queries)) return 1;

    if (!processQueries("output/output_b3.txt", pre, queries)) return 1;
    
    return 0;
}

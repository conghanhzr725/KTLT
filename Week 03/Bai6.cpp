#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

bool readArray(const string& path, vector<int>& a) {
    ifstream inA(path);
    if (!inA.is_open()) { cerr << "Không thể mở file mảng\n"; return false; }
    int n;
    if (inA >> n) {
        int v;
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

void buildFrequencyPrefix(const vector<int>& a, vector<vector<int>>& pre) {
    pre.assign(101, vector<int>(a.size(), 0));
    for (int v = 0; v <= 100; ++v) {
        if (!a.empty()) pre[v][0] = (a[0] == v) ? 1 : 0;
        for (size_t i = 1; i < a.size(); ++i) {
            pre[v][i] = pre[v][i-1] + ((a[i] == v) ? 1 : 0);
        }
    }
}

bool processQueries(const string& outPath, const vector<int>& a, const vector<vector<int>>& pre, const vector<pair<int, int>>& queries) {
    ofstream out(outPath);
    if (!out.is_open()) { cerr << "Không thể mở file output\n"; return false; }
    for (auto query : queries) {
        int l = query.first, r = query.second;
        if (l < 0 || r >= (int)a.size() || l > r) {
            out << "INVALID\n";
            continue;
        }
        int best_v = -1, max_cnt = -1;
        for (int v = 0; v <= 100; ++v) {
            int cnt = pre[v][r] - (l > 0 ? pre[v][l-1] : 0);
            if (cnt > max_cnt) {
                max_cnt = cnt;
                best_v = v;
            } else if (cnt == max_cnt && v < best_v) {
                best_v = v;
            }
        }
        out << best_v << "\n";
    }
    out.close();
    return true;
}

int main() {
    vector<int> a;
    if (!readArray("data/array.txt", a)) return 1;

    vector<vector<int>> pre;
    buildFrequencyPrefix(a, pre);

    vector<pair<int, int>> queries;
    if (!readQueries("data/queries.txt", queries)) return 1;

    if (!processQueries("output/output_b6.txt", a, pre, queries)) return 1;
    
    return 0;
}

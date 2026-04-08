#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>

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

vector<long long> buildPrefix(const vector<long long>& a) {
    vector<long long> pre(a.size(), 0);
    if (!a.empty()) {
        pre[0] = a[0];
        for (size_t i = 1; i < a.size(); ++i) pre[i] = pre[i-1] + a[i];
    }
    return pre;
}

bool rangeAverage(const vector<long long>& pre, int l, int r, double& avg) {
    int n = pre.size();
    if (l < 0 || r >= n || l > r) return false;
    long long sum = pre[r] - (l > 0 ? pre[l-1] : 0);
    avg = (double)sum / (r - l + 1);
    return true;
}

bool processAverages(const string& outPath, const vector<long long>& pre, const vector<pair<int, int>>& queries) {
    ofstream out(outPath);
    if (!out.is_open()) { cerr << "Không thể mở file output\n"; return false; }
    out << fixed << setprecision(6);
    for (auto query : queries) {
        double avg;
        if (rangeAverage(pre, query.first, query.second, avg)) {
            out << avg << "\n";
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

    vector<long long> pre = buildPrefix(a);

    vector<pair<int, int>> queries;
    if (!readQueries("data/queries.txt", queries)) return 1;

    if (!processAverages("output/output_b4.txt", pre, queries)) return 1;
    
    return 0;
}

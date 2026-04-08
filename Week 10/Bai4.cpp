#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>

using namespace std;

void readArr(const string& path, vector<long long>& a) {
    ifstream in(path);
    if (!in.is_open()) return;
    long long v;
    while (in >> v) a.push_back(v);
    in.close();
}

void handleSUM(const vector<long long>& pre, int l, int r, ofstream& out) {
    int n = pre.size() - 1;
    if (l < 0 || r >= n || l > r) { out << "INVALID\n"; return; }
    out << pre[r+1] - pre[l] << "\n";
}

void handleAVG(const vector<long long>& pre, int l, int r, ofstream& out) {
    int n = pre.size() - 1;
    if (l < 0 || r >= n || l > r) { out << "INVALID\n"; return; }
    double avg = (double)(pre[r+1] - pre[l]) / (r - l + 1);
    out << fixed << setprecision(6) << avg << "\n";
}

void handleCNT(const vector<long long>& a, int l, int r, long long v, ofstream& out) {
    int n = a.size();
    if (l < 0 || r >= n || l > r) { out << "INVALID\n"; return; }
    int cnt = 0;
    for (int i=l; i<=r; ++i) if (a[i] == v) cnt++;
    out << cnt << "\n";
}

int main() {
    vector<long long> a;
    readArr("data/data_b4.csv", a);
    int n = a.size();
    vector<long long> pre(n + 1, 0);
    for (int i=0; i<n; ++i) pre[i+1] = pre[i] + a[i];

    ifstream inQ("data/queries_b4.txt");
    ofstream out("output/output_b4.txt");
    if (!inQ.is_open() || !out.is_open()) return 1;

    string type;
    while (inQ >> type) {
        if (type == "SUM") {
            int l, r; inQ >> l >> r; handleSUM(pre, l, r, out);
        } else if (type == "AVG") {
            int l, r; inQ >> l >> r; handleAVG(pre, l, r, out);
        } else if (type == "CNT") {
            int l, r; long long v; inQ >> l >> r >> v; handleCNT(a, l, r, v, out);
        } else {
            out << "INVALID\n";
            string dump; getline(inQ, dump);
        }
    }
    inQ.close(); out.close();
    return 0;
}

#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

typedef vector<vector<long long>> FMatrix;

struct Query { int x1, y1, x2, y2; };

bool readData(const string& pathMat, FMatrix& mat, const string& pathQ, vector<Query>& queries) {
    ifstream in(pathMat);
    if (!in.is_open()) { cerr << "Không thể mở file " << pathMat << "\n"; return false; }
    int m, n;
    if (in >> m >> n) {
        mat.assign(m, vector<long long>(n, 0));
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (!(in >> mat[i][j])) mat[i][j] = 0;
            }
        }
    }
    in.close();

    ifstream inQ(pathQ);
    if (!inQ.is_open()) { cerr << "Không thể mở file " << pathQ << "\n"; return false; }
    int q;
    if (inQ >> q) {
        for (int i = 0; i < q; ++i) {
            Query qy;
            if (inQ >> qy.x1 >> qy.y1 >> qy.x2 >> qy.y2) queries.push_back(qy);
        }
    }
    inQ.close();
    return true;
}

FMatrix buildPre2D(const FMatrix& a) {
    if (a.empty() || a[0].empty()) return FMatrix();
    int m = a.size(), n = a[0].size();
    FMatrix pre(m, vector<long long>(n, 0));
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            long long top = (i > 0) ? pre[i-1][j] : 0;
            long long left = (j > 0) ? pre[i][j-1] : 0;
            long long topLeft = (i > 0 && j > 0) ? pre[i-1][j-1] : 0;
            pre[i][j] = a[i][j] + top + left - topLeft;
        }
    }
    return pre;
}

bool sumRect(const FMatrix& pre, int x1, int y1, int x2, int y2, long long& ans) {
    if (pre.empty() || pre[0].empty()) return false;
    int m = pre.size(), n = pre[0].size();
    if (x1 < 0 || y1 < 0 || x2 >= m || y2 >= n || x1 > x2 || y1 > y2) return false;
    
    long long total = pre[x2][y2];
    long long top = (x1 > 0) ? pre[x1-1][y2] : 0;
    long long left = (y1 > 0) ? pre[x2][y1-1] : 0;
    long long topLeft = (x1 > 0 && y1 > 0) ? pre[x1-1][y1-1] : 0;
    
    ans = total - top - left + topLeft;
    return true;
}

bool writeOutput(const string& path, const FMatrix& pre, const vector<Query>& queries) {
    ofstream out(path);
    if (!out.is_open()) { cerr << "Không thể mở file " << path << "\n"; return false; }
    for (const auto& q : queries) {
        long long ans;
        if (sumRect(pre, q.x1, q.y1, q.x2, q.y2, ans)) {
            out << ans << "\n";
        } else {
            out << "INVALID\n";
        }
    }
    out.close();
    return true;
}

int main() {
    FMatrix mat;
    vector<Query> queries;
    if (!readData("data/matrix_b4.txt", mat, "data/queries_b4.txt", queries)) return 1;

    FMatrix pre = buildPre2D(mat);

    if (!writeOutput("output/output_b4.txt", pre, queries)) return 1;

    return 0;
}

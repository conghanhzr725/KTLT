#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

long long binPow(long long base, long long exp, long long mod) {
    long long res = 1;
    base %= mod;
    while (exp > 0) {
        if (exp % 2 == 1) res = (res * base) % mod;
        base = (base * base) % mod;
        exp /= 2;
    }
    return res;
}

long long modInverse(long long n, long long M) {
    return binPow(n, M - 2, M);
}

bool readArrayAndModulo(const string& path, vector<long long>& a, long long& M) {
    ifstream inA(path);
    if (!inA.is_open()) { cerr << "Không thể mở file mảng\n"; return false; }
    int n;
    if (inA >> n) {
        long long v;
        for (int i=0; i<n && inA>>v; ++i) a.push_back(v);
    }
    if (!(inA >> M)) M = 1000000007; 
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

void buildPrefixProduct(const vector<long long>& a, long long M, vector<long long>& preProd, vector<int>& countZero) {
    preProd.assign(a.size(), 1);
    countZero.assign(a.size(), 0);
    
    if (!a.empty()) {
        preProd[0] = (a[0] == 0) ? 1 : (a[0] % M);
        countZero[0] = (a[0] == 0) ? 1 : 0;
        for (size_t i=1; i<a.size(); ++i) {
            long long val = (a[i] == 0) ? 1 : (a[i] % M);
            preProd[i] = (preProd[i-1] * val) % M;
            countZero[i] = countZero[i-1] + ((a[i] == 0) ? 1 : 0);
        }
    }
}

bool processQueries(const string& outPath, const vector<long long>& a, long long M, const vector<long long>& preProd, const vector<int>& countZero, const vector<pair<int, int>>& queries) {
    ofstream out(outPath);
    if (!out.is_open()) { cerr << "Không thể mở file output\n"; return false; }
    
    for (auto query : queries) {
        int l = query.first, r = query.second;
        if (l < 0 || r >= (int)a.size() || l > r) {
            out << "INVALID\n";
            continue;
        }
        int zeroes = countZero[r] - (l > 0 ? countZero[l-1] : 0);
        if (zeroes > 0) {
            out << "0\n";
        } else {
            long long rightProd = preProd[r];
            long long leftProd = (l > 0) ? preProd[l-1] : 1;
            long long ans = (rightProd * modInverse(leftProd, M)) % M;
            out << ans << "\n";
        }
    }
    out.close();
    return true;
}

int main() {
    vector<long long> a;
    long long M;
    if (!readArrayAndModulo("data/array_b8.txt", a, M)) return 1;

    vector<long long> preProd;
    vector<int> countZero;
    buildPrefixProduct(a, M, preProd, countZero);

    vector<pair<int, int>> queries;
    if (!readQueries("data/queries.txt", queries)) return 1;

    if (!processQueries("output/output_b8.txt", a, M, preProd, countZero, queries)) return 1;

    return 0;
}

#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

bool readConfig(const string& path, int& k) {
    ifstream cfg(path);
    if (!cfg.is_open()) { cerr << "Không thể mở file " << path << "\n"; return false; }
    if (!(cfg >> k)) { cerr << "Lỗi cấu hình\n"; cfg.close(); return false; }
    cfg.close();
    return true;
}

bool readArray(const string& path, vector<int>& a) {
    ifstream arr(path);
    if (!arr.is_open()) { cerr << "Không thể mở file " << path << "\n"; return false; }
    int n;
    if (arr >> n) {
        int v;
        for (int i=0; i<n && arr>>v; ++i) a.push_back(v);
    }
    arr.close();
    return true;
}

void countElements(const vector<int>& a, int k, int& ge, int& lt) {
    ge = 0; lt = 0;
    for (int v : a) {
        if (v >= k) ge++;
        else lt++;
    }
}

bool writeOutput(const string& path, int ge, int lt) {
    ofstream out(path);
    if (!out.is_open()) { cerr << "Không thể mở file output " << path << "\n"; return false; }
    out << "count_ge_k=" << ge << " / count_lt_k=" << lt << "\n";
    out.close();
    return true;
}

int main() {
    string configPath = "data/config_b2.txt";
    string arrPath = "data/arrayInt_b2.txt";
    string outPath = "output/output_b2.txt";
    
    int k;
    if (!readConfig(configPath, k)) return 1;
    
    vector<int> a;
    if (!readArray(arrPath, a)) return 1;
    
    int ge, lt;
    countElements(a, k, ge, lt);
    
    if (!writeOutput(outPath, ge, lt)) return 1;
    return 0;
}

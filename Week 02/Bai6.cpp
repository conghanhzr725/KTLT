#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

bool readArray(const string& path, vector<int>& a) {
    ifstream in(path);
    if (!in.is_open()) { cerr << "Không thể mở file\n"; return false; }
    int n;
    if (in >> n) {
        int v;
        for (int i=0; i<n && in>>v; ++i) a.push_back(v);
    }
    in.close();
    return true;
}

void findMax(const vector<int>& a, int& max_val, int& max_idx) {
    if (a.empty()) return;
    max_val = a[0];
    max_idx = 0;
    for (int i=1; i<(int)a.size(); ++i) {
        if (a[i] > max_val) {
            max_val = a[i];
            max_idx = i;
        }
    }
}

bool writeOutput(const string& path, const vector<int>& a, int max_val, int max_idx) {
    ofstream out(path);
    if (!out.is_open()) { cerr << "Không thể mở file output\n"; return false; }
    if (a.empty()) out << "Rỗng\n";
    else {
        out << "max_val=" << max_val << " / max_idx=" << max_idx << "\n";
    }
    out.close();
    return true;
}

int main() {
    vector<int> a;
    if (!readArray("data/arrayInt_b2.txt", a)) return 1;
    
    int max_val = 0, max_idx = 0;
    findMax(a, max_val, max_idx);
    
    if (!writeOutput("output/output_b6.txt", a, max_val, max_idx)) return 1;
    
    return 0;
}

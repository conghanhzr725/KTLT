#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

int main() {
    ifstream in("data/array_sorted.txt");
    if (!in.is_open()) { cerr << "Không thể mở file mảng\n"; return 1; }
    int n;
    vector<long long> a;
    if (in >> n) {
        long long v;
        for (int i=0; i<n && in>>v; ++i) a.push_back(v);
    }
    in.close();

    ifstream cIn("data/config_K_b5.txt");
    if (!cIn.is_open()) { cerr << "Không thể mở file config\n"; return 1; }
    long long K;
    if (!(cIn >> K)) K = 0;
    cIn.close();

    ofstream out("output/output_b5.txt");
    if (!out.is_open()) { cerr << "Không thể mở file output\n"; return 1; }

    bool found = false;
    if (!a.empty()) {
        int left = 0, right = a.size() - 1;
        while (left < right) {
            long long sum = a[left] + a[right];
            if (sum == K) {
                out << left << " " << right << " " << a[left] << " " << a[right] << "\n";
                found = true;
                left++;
                right--;
            } else if (sum < K) {
                left++;
            } else {
                right--;
            }
        }
    }
    
    if (!found) out << "NONE\n";
    out.close();
    return 0;
}

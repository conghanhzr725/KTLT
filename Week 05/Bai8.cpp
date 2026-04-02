#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>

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

    ofstream out("output/output_b8.txt");
    if (!out.is_open()) { cerr << "Không thể mở file output\n"; return 1; }

    if (a.size() < 2) {
        out << "NONE\n";
    } else {
        int left = 0, right = a.size() - 1;
        long long closest_diff = -1;
        int best_i = -1, best_j = -1;
        
        while (left < right) {
            long long sum = a[left] + a[right];
            long long diff = abs(sum - K);
            
            if (closest_diff == -1 || diff < closest_diff) {
                closest_diff = diff;
                best_i = left;
                best_j = right;
            } else if (diff == closest_diff) {
                if (left < best_i) {
                    best_i = left;
                    best_j = right;
                }
            }
            
            if (sum == K) {
                break; 
            } else if (sum < K) {
                left++;
            } else {
                right--;
            }
        }
        out << best_i << " " << best_j << " " << (a[best_i] + a[best_j]) << "\n";
    }
    out.close();
    return 0;
}

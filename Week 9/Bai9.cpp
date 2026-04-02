#include <iostream>
#include <fstream>
#include <string>
#include <unordered_set>
#include <sstream>
#include <iomanip>

using namespace std;

unordered_set<string> getWords(const string& path) {
    unordered_set<string> words;
    ifstream in(path);
    if (in.is_open()) {
        string w;
        while (in >> w) {
            string r; 
            for(char c : w) r += tolower(c);
            words.insert(r);
        }
        in.close();
    }
    return words;
}

int main() {
    unordered_set<string> A = getWords("data/textA_b9.txt");
    unordered_set<string> B = getWords("data/textB_b9.txt");
    
    int intersection_sz = 0;
    for (const string& w : A) {
        if (B.count(w)) intersection_sz++;
    }
    int union_sz = A.size() + B.size() - intersection_sz;

    double jaccard = (union_sz == 0) ? 0.0 : (double)intersection_sz / union_sz;

    ofstream out("output/similarity_b9.txt");
    if (out.is_open()) {
        out << fixed << setprecision(6) << jaccard << "\n";
        out.close();
    }
    return 0;
}

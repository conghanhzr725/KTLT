#include <iostream>
#include <fstream>
#include <string>
#include <sstream>

using namespace std;

bool processText(const string& inPath, const string& outPath) {
    ifstream in(inPath);
    if (!in.is_open()) { cerr << "Không thể mở file " << inPath << "\n"; return false; }
    
    int lines = 0, words = 0, chars = 0;
    string line;
    while (getline(in, line)) {
        lines++;
        chars += line.length();
        
        stringstream ss(line);
        string word;
        while (ss >> word) words++;
    }
    in.close();

    ofstream out(outPath);
    if (!out.is_open()) { cerr << "Không thể mở file output\n"; return false; }
    out << "lines=" << lines << "\n";
    out << "words=" << words << "\n";
    out << "chars=" << chars << "\n";
    out.close();
    return true;
}

int main() {
    if (!processText("data/text_b1.txt", "output/stats_b1.txt")) return 1;
    return 0;
}

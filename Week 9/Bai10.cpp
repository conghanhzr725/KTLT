#include <iostream>
#include <fstream>
#include <string>

using namespace std;

string encryptCaesar(const string& s, int K) {
    string r = s;
    K = (K % 26 + 26) % 26;
    for (char& c : r) {
        if (c >= 'a' && c <= 'z') {
            c = 'a' + (c - 'a' + K) % 26;
        } else if (c >= 'A' && c <= 'Z') {
            c = 'A' + (c - 'A' + K) % 26;
        }
    }
    return r;
}

int main() {
    ifstream conf("data/config_b10.txt");
    int K = 0;
    if (conf.is_open()) {
        conf >> K;
        conf.close();
    }

    ifstream in("data/text_b10.txt");
    ofstream out("output/cipher_b10.txt");
    if (!in.is_open() || !out.is_open()) return 1;

    string line;
    while (getline(in, line)) {
        if (!line.empty()) {
            out << encryptCaesar(line, K) << "\n";
        }
    }
    in.close(); out.close();

    return 0;
}

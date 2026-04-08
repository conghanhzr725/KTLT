#include <iostream>
#include <fstream>
#include <string>

using namespace std;

void replaceAll(string& s, const string& from, const string& to) {
    if (from.empty()) return;
    size_t start_pos = 0;
    while ((start_pos = s.find(from, start_pos)) != string::npos) {
        s.replace(start_pos, from.length(), to);
        start_pos += to.length(); 
    }
}

int main() {
    ifstream conf("data/config_b6.txt");
    string from, to;
    if (conf.is_open()) {
        getline(conf, from);
        getline(conf, to);
        conf.close();
    }
    
    ifstream in("data/text_b6.txt");
    ofstream out("output/replaced_b6.txt");
    if (!in.is_open() || !out.is_open()) return 1;

    string line;
    while (getline(in, line)) {
        replaceAll(line, from, to);
        out << line << "\n";
    }
    in.close(); out.close();
    return 0;
}

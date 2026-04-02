#include <iostream>
#include <fstream>
#include <string>

using namespace std;

string extractBrackets(const string& s, size_t& pos) {
    size_t start = s.find('[', pos);
    if (start == string::npos) return "";
    size_t end = s.find(']', start);
    if (end == string::npos) return "";
    pos = end + 1;
    return s.substr(start + 1, end - start - 1);
}

int main() {
    ifstream in("data/log_b8.txt");
    ofstream out("output/parsed_b8.csv");
    if (!in.is_open() || !out.is_open()) return 1;

    out << "ip,message\n";
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        size_t pos = 0;
        string ip = extractBrackets(line, pos);
        string date = extractBrackets(line, pos);
        string msg = extractBrackets(line, pos);
        if (!ip.empty() && !msg.empty()) {
            out << ip << "," << msg << "\n";
        }
    }
    in.close(); out.close();
    return 0;
}

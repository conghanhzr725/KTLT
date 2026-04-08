#include <iostream>
#include <fstream>
#include <unordered_set>
#include <string>
#include <sstream>

using namespace std;

string toLower(const string& s) {
    string r = s; 
    for (char& c : r) c = tolower(c); 
    return r;
}

int main() {
    ifstream conf("data/config_b5.txt");
    unordered_set<string> stops;
    if (conf.is_open()) {
        string w; 
        while (conf >> w) stops.insert(toLower(w));
        conf.close();
    }

    ifstream in("data/text_b5.txt");
    ofstream out("output/filtered_b5.txt");
    if (!in.is_open() || !out.is_open()) return 1;

    string line;
    while (getline(in, line)) {
        stringstream ss(line);
        string w;
        bool first = true;
        while (ss >> w) {
            if (stops.count(toLower(w)) == 0) {
                if (!first) out << " ";
                out << w;
                first = false;
            }
        }
        if (!first) out << "\n";
    }
    in.close(); out.close();
    return 0;
}

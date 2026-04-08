#include <iostream>
#include <string>
#include <vector>
#include <sstream>

using namespace std;

string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (string::npos == first) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}
vector<string> splitCSV(const string& line) {
    vector<string> result;
    if (line.empty()) {
        result.push_back("");
        return result;
    }
    stringstream ss(line);
    string token;
    while (getline(ss, token, ',')) {
        result.push_back(trim(token));
    }
    
    // Handle the case where the line ends with a comma
    if (!line.empty() && line.back() == ',') {
        result.push_back("");
    }
    return result;
}

int main() {
    string line;
    cout << "Nhap dong CSV: ";
    if (getline(cin, line)) {
        vector<string> fields = splitCSV(line);
        cout << fields.size() << " truong" << endl;
        for (const string& field : fields) {
            cout << "'" << field << "'" << endl;
        }
    }
    return 0;
}

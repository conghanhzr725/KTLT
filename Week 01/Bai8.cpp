#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>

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
    if (!line.empty() && line.back() == ',') {
        result.push_back("");
    }
    return result;
}

bool isMissingToken(string t) {
    t = trim(t);
    if (t.empty()) return true;
    string lower_t = t;
    transform(lower_t.begin(), lower_t.end(), lower_t.begin(), ::tolower);
    return (lower_t == "na" || lower_t == "nan" || lower_t == "n/a");
}

bool readConfig(const string& path, double& lo, double& hi) {
    ifstream cfgFile(path);
    if (!cfgFile.is_open()) {
        cerr << "Error: Cannot open config file " << path << endl;
        return false;
    }
    string line;
    if (getline(cfgFile, line)) lo = stod(trim(line));
    if (getline(cfgFile, line)) hi = stod(trim(line));
    cfgFile.close();
    return true;
}

bool filterData(const string& inPath, const string& outPath, double lo, double hi, int& kept, int& dropped) {
    ifstream inFile(inPath);
    if (!inFile.is_open()) {
        cerr << "Error: Cannot open data file " << inPath << endl;
        return false;
    }
    
    ofstream outFile(outPath);
    if (!outFile.is_open()) {
        cerr << "Error: Cannot open output file " << outPath << endl;
        return false;
    }
    
    kept = 0;
    dropped = 0;
    bool first_row = true;
    string line;
    
    while (getline(inFile, line)) {
        vector<string> cells = splitCSV(line);
        if (cells.size() < 2) continue; 
        
        string id_str = cells[0];
        string val_str = cells[1];
        
        if (first_row) {
            first_row = false;
            // output header
            if (id_str == "id" || isalpha(id_str[0])) {
                outFile << id_str << "," << val_str << "\n";
                continue;
            }
        }
        
        if (isMissingToken(val_str)) {
            dropped++;
            continue;
        }
        
        try {
            double v = stod(val_str);
            if (v >= lo && v <= hi) {
                outFile << line << "\n";
                kept++;
            } else {
                dropped++;
            }
        } catch(...) {
            dropped++;
        }
    }
    
    outFile << "kept=" << kept << " / dropped=" << dropped << "\n";
    
    inFile.close();
    outFile.close();
    return true;
}

int main() {
    string configPath = "data/config_b8.txt";
    string inputPath = "data/data_b8.csv";
    string outputPath = "output/filtered_b8.csv";
    
    double lo = 0, hi = 0;
    if (!readConfig(configPath, lo, hi)) return 1;
    
    int kept = 0, dropped = 0;
    if (!filterData(inputPath, outputPath, lo, hi, kept, dropped)) return 1;
    
    cout << "Da loc du tri va tong hop cho Bai 8. Ket qua trong " << outputPath << endl;
    return 0;
}

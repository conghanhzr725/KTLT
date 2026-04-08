#include <iostream>
#include <fstream>
#include <string>

using namespace std;

struct LogStats {
    int infoCount = 0;
    int warnCount = 0;
    int errorCount = 0;
    string first_error = "NONE";
    string last_error = "NONE";
};

string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (string::npos == first) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

bool parseLogFile(const string& path, LogStats& stats) {
    ifstream inFile(path);
    if (!inFile.is_open()) {
        cerr << "Error: Cannot open " << path << endl;
        return false;
    }
    
    string line;
    while (getline(inFile, line)) {
        line = trim(line);
        if (line.empty()) continue;
        
        size_t bracket1 = line.find('[');
        size_t bracket2 = line.find(']');
        
        if (bracket1 != string::npos && bracket2 != string::npos && bracket2 > bracket1) {
            string timestamp = trim(line.substr(0, bracket1));
            string level = line.substr(bracket1 + 1, bracket2 - bracket1 - 1);
            
            if (level == "INFO") {
                stats.infoCount++;
            } else if (level == "WARN") {
                stats.warnCount++;
            } else if (level == "ERROR") {
                stats.errorCount++;
                if (stats.first_error == "NONE") {
                    stats.first_error = timestamp;
                }
                stats.last_error = timestamp;
            }
        }
    }
    inFile.close();
    return true;
}

bool writeSummary(const string& path, const LogStats& stats) {
    ofstream outFile(path);
    if (!outFile.is_open()) {
        cerr << "Error: Cannot open output " << path << endl;
        return false;
    }
    
    outFile << "INFO=" << stats.infoCount 
            << " / WARN=" << stats.warnCount 
            << " / ERROR=" << stats.errorCount 
            << " / first_error=" << stats.first_error 
            << " / last_error=" << stats.last_error << "\n";
            
    outFile.close();
    return true;
}

int main() {
    string inputPath = "data/log_b10.txt";
    string outputPath = "output/summary_b10.txt";
    
    LogStats stats;
    if (!parseLogFile(inputPath, stats)) {
        return 1;
    }
    
    if (!writeSummary(outputPath, stats)) {
        return 1;
    }
    
    cout << "Da phan tich log. Ket qua tai " << outputPath << "\n";
    return 0;
}

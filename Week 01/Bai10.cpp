#include <iostream>
#include <fstream>
#include <string>

using namespace std;

struct LogStats {
    int    infoCount  = 0;
    int    warnCount  = 0;
    int    errorCount = 0;
    string firstError = "NONE";
    string lastError  = "NONE";
};

// Loại bỏ khoảng trắng, \t, \r, \n ở hai đầu chuỗi
string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, last - first + 1);
}

// Parse file log, đếm INFO/WARN/ERROR và ghi nhận timestamp lỗi đầu/cuối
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
        size_t b1 = line.find('[');
        size_t b2 = line.find(']');
        if (b1 == string::npos || b2 == string::npos || b2 <= b1) continue;
        string timestamp = trim(line.substr(0, b1));
        string level     = line.substr(b1 + 1, b2 - b1 - 1);
        if      (level == "INFO")  { stats.infoCount++;  }
        else if (level == "WARN")  { stats.warnCount++;  }
        else if (level == "ERROR") {
            stats.errorCount++;
            if (stats.firstError == "NONE") stats.firstError = timestamp;
            stats.lastError = timestamp;
        }
    }
    inFile.close();
    return true;
}

// Ghi tóm tắt thống kê log ra file
bool writeSummary(const string& path, const LogStats& stats) {
    ofstream outFile(path);
    if (!outFile.is_open()) {
        cerr << "Error: Cannot open output " << path << endl;
        return false;
    }
    outFile << "INFO="        << stats.infoCount
            << " / WARN="     << stats.warnCount
            << " / ERROR="    << stats.errorCount
            << " / first_error=" << stats.firstError
            << " / last_error="  << stats.lastError << "\n";
    outFile.close();
    return true;
}

int main() {
    const string inputPath  = "data/log_b10.txt";
    const string outputPath = "output/summary_b10.txt";

    LogStats stats;
    if (!parseLogFile(inputPath, stats))  return 1;
    if (!writeSummary(outputPath, stats)) return 1;

    cout << "Da phan tich log. Ket qua tai " << outputPath << "\n";
    return 0;
}

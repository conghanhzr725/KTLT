#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

// Hàm hỗ trợ trim (loại bỏ khoảng trắng, \t, \r, \n ở 2 đầu)
string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (string::npos == first) {
        return "";
    }
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

// Đọc toàn bộ các dòng vào vector lines
bool readLines(const string& path, vector<string>& lines) {
    ifstream inFile(path);
    if (!inFile.is_open()) {
        cerr << "Error: Cannot open file " << path << endl;
        return false;
    }
    
    string line;
    while (getline(inFile, line)) {
        lines.push_back(line);
    }
    
    inFile.close();
    return true;
}

// Ghi kết quả thống kê ra file
bool writeOutput(const string& path, int non_empty, int empty) {
    ofstream outFile(path);
    if (!outFile.is_open()) {
        cerr << "Error: Cannot open output file " << path << endl;
        return false;
    }
    
    outFile << "non_empty=" << non_empty << " / empty=" << empty << "\n";
    outFile.close();
    return true;
}

int main() {
    string inputPath = "data/text_b1.txt";
    string outputPath = "output/output_b1.txt";
    
    vector<string> lines;
    if (!readLines(inputPath, lines)) {
        return 1;
    }
    
    int empty_count = 0;
    int non_empty_count = 0;
    
    for (const string& line : lines) {
        if (trim(line).empty()) {
            empty_count++;
        } else {
            non_empty_count++;
        }
    }
    
    if (!writeOutput(outputPath, non_empty_count, empty_count)) {
        return 1;
    }
    
    cout << "Thong ke thanh cong! Ket qua luu tai " << outputPath << endl;
    return 0;
}

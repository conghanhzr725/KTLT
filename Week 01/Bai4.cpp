#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <iomanip>

using namespace std;


struct Stats {
    int count;
    int missing;
    double min_val;
    double max_val;
    double mean_val;
};

string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (string::npos == first) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

bool isMissingToken(string t) {
    t = trim(t);
    if (t.empty()) return true;
    string lower_t = t;
    transform(lower_t.begin(), lower_t.end(), lower_t.begin(), ::tolower);
    return (lower_t == "na" || lower_t == "nan" || lower_t == "n/a");
}

bool readCSV1Col(const string& path, vector<double>& valid_data, int& missing) {
    ifstream inFile(path);
    if (!inFile.is_open()) {
        cerr << "Error: Cannot open file " << path << endl;
        return false;
    }
    
    string line;
    bool first_row = true;
    missing = 0;
    
    while (getline(inFile, line)) {
        if (first_row) {
            first_row = false;
            // Kiem tra thu dong dau co phai header
            string t = trim(line);
            if (!t.empty() && isalpha(t[0]) && !isMissingToken(t)) {
                continue; // day la header, bo qua
            }
        }
        
        if (isMissingToken(line)) {
            missing++;
        } else {
            try {
                double val = stod(trim(line));
                valid_data.push_back(val);
            } catch(...) {
                missing++; // Neu khong the parse, coi nhu missing
            }
        }
    }
    inFile.close();
    return true;
}

Stats computeStats(const vector<double>& data) {
    Stats st;
    st.count = data.size();
    st.missing = 0; 
    if (st.count == 0) return st;
    
    st.min_val = data[0];
    st.max_val = data[0];
    long double sum = 0;
    
    for (double v : data) {
        if (v < st.min_val) st.min_val = v;
        if (v > st.max_val) st.max_val = v;
        sum += v;
    }
    st.mean_val = (double)(sum / st.count);
    return st;
}

int main() {
    string inputPath = "data/data_b4.csv";
    string outputPath = "output/output_b4.txt";
    
    vector<double> valid_data;
    int missing = 0;
    
    if (!readCSV1Col(inputPath, valid_data, missing)) {
        return 1;
    }
    
    Stats st = computeStats(valid_data);
    st.missing = missing; // Gan so luong missing da dem vao struc
    
    ofstream outFile(outputPath);
    if (!outFile.is_open()) {
        cerr << "Error: Cannot open output file " << outputPath << endl;
        return 1;
    }
    
    outFile << fixed << setprecision(2);
    outFile << "count=" << st.count << " / missing=" << st.missing << " / ";
    if (st.count == 0) {
        outFile << "min=N/A / max=N/A / mean=N/A\n";
    } else {
        outFile << "min=" << st.min_val << " / max=" << st.max_val << " / mean=" << st.mean_val << "\n";
    }
    
    outFile.close();
    cout << "Da thong ke Bai 4. Ket qua ghi ra " << outputPath << endl;
    return 0;
}

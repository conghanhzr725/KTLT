#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <unordered_map>

using namespace std;

struct Record { string id; double score; int original_idx; };

void readRecords(const string& path, vector<Record>& records) {
    ifstream in(path); if (!in.is_open()) return;
    string line; if (getline(in, line)) {}
    int idx = 0;
    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line); string id, s_score;
        if (getline(ss, id, ',') && getline(ss, s_score)) {
            try { records.push_back({id, stod(s_score), idx++}); } catch(...) {}
        }
    }
    in.close();
}

void processQueries(const string& qPath, const string& oPath, const vector<Record>& records, const unordered_map<string, int>& ranks) {
    ifstream in(qPath); if (!in.is_open()) return;
    ofstream out(oPath); if (!out.is_open()) return;
    
    string query_id;
    while (in >> query_id) {
        if (ranks.count(query_id)) {
            int rank = ranks.at(query_id);
            const Record& r = records[rank - 1]; // rank is 1-based but index in sorted is rank-1
            out << "rank=" << rank << ",id=" << r.id << ",score=" << r.score << "\n";
        } else {
            out << "NOT_FOUND: " << query_id << "\n";
        }
    }
    in.close(); out.close();
}

int main() {
    vector<Record> records;
    readRecords("data/records_b8.csv", records);
    
    // Stable sort descending
    stable_sort(records.begin(), records.end(), [](const Record& a, const Record& b) {
        return a.score > b.score; 
    });
    
    unordered_map<string, int> ranks;
    for (size_t i=0; i<records.size(); ++i) {
        if (ranks.find(records[i].id) == ranks.end()) {
            ranks[records[i].id] = i + 1; // 1-based
        }
    }
    
    processQueries("data/queries_b8.txt", "output/output_b8.txt", records, ranks);
    return 0;
}

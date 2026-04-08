#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <unordered_set>

using namespace std;

bool processWords(const string& path, long long& total_words, size_t& unique_words_count) {
    ifstream inFile(path);
    if (!inFile.is_open()) {
        cerr << "Error: Cannot open file " << path << endl;
        return false;
    }
    
    unordered_set<string> unique_words;
    total_words = 0;
    string line;
    while (getline(inFile, line)) {
        stringstream ss(line);
        string word;
        // stringstream operator>> tu dong tach tu theo khoang trang \t \n \r
        while (ss >> word) { 
            total_words++;
            unique_words.insert(word);
        }
    }
    inFile.close();
    unique_words_count = unique_words.size();
    return true;
}

int main() {
    string inputPath = "data/words_b6.txt";
    
    long long total_words = 0;
    size_t unique_words = 0;
    
    if (!processWords(inputPath, total_words, unique_words)) {
        return 1;
    }
    
    cout << "total_words=" << total_words << " / unique_words=" << unique_words << "\n";
    return 0;
}
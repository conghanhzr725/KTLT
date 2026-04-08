#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

string expandAroundCenter(const string& s, int left, int right) {
    int L = left, R = right;
    while (L >= 0 && R < s.length() && s[L] == s[R]) {
        L--; R++;
    }
    return s.substr(L + 1, R - L - 1);
}

string longestPalindrome(const string& s) {
    if (s.empty()) return "";
    string longest = "";
    for (int i = 0; i < s.length(); ++i) {
        string p1 = expandAroundCenter(s, i, i);
        if (p1.length() > longest.length()) longest = p1;
        string p2 = expandAroundCenter(s, i, i + 1);
        if (p2.length() > longest.length()) longest = p2;
    }
    return longest;
}

int main() {
    ifstream in("data/text_b7.txt");
    ofstream out("output/palindrome_b7.txt");
    if (!in.is_open() || !out.is_open()) return 1;

    string line;
    while (getline(in, line)) {
        if (!line.empty()) {
            out << longestPalindrome(line) << "\n";
        }
    }
    in.close(); out.close();
    return 0;
}

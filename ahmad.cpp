#include <iostream>
#include <string>
#include <stdexcept>
#include <numeric>
#include <sstream>
using namespace std;

int mod26(int n) { return (n % 26 + 26) % 26; }

string letters(string s, bool spaces = false) {
    string result;
    for (char c : s) {
        if (c >= 'a' && c <= 'z') c = char(c - 'a' + 'A');
        if (c >= 'A' && c <= 'Z') result += c;
        else if (!(spaces && c == ' '))
            throw invalid_argument("Use English letters only.");
    }
    if (result.empty()) throw invalid_argument("Empty text or key.");
    return result;
}

string readText(const string& prompt) {
    cout << prompt;
    string s;
    getline(cin, s);
    return s;
}

string phrase(const string& raw, bool spaces = false) {
    string s = letters(raw, spaces);
    if (s.size() < 10) throw invalid_argument("Minimum 10 letters.");
    return s;
}

int shiftKey(const string& raw) {
    istringstream in(raw);
    int k;
    char extra;
    if (!(in >> k) || (in >> extra) || k < 1 || k > 25)
        throw invalid_argument("Shift must be an integer from 1 to 25.");
    return k;
}

string caesar(const string& s, int k, bool decrypt = false) {
    string out;
    for (char c : s)
        out += char('A' + mod26(c - 'A' + (decrypt ? -k : k)));
    return out;
}

string formatting(const string& raw) {
    string meta;
    for (char c : raw)
        meta += c == ' ' ? ' ' : (c >= 'a' && c <= 'z' ? 'L' : 'U');
    return meta;
}

string restore(const string& s, const string& meta) {
    string out;
    size_t i = 0;
    for (char c : meta) {
        if (c == ' ') out += ' ';
        else {
            char a = s.at(i++);
            out += (c == 'L') ? char(a - 'A' + 'a') : a;
        }
    }
    return out;
}

int main() {
    try {
        string raw = readText("Original phrase: ");
        string input = phrase(raw, true);
        string meta = formatting(raw);
        int k = shiftKey(readText("Shift key (1-25): "));
        string encrypted = caesar(input, k);
        string decrypted = caesar(encrypted, k, true);
        cout << "\nNormalized input: " << input << '\n';
        cout << "Encrypted: " << encrypted << '\n';
        cout << "Decrypted: " << restore(decrypted, meta) << '\n';
        return decrypted == input ? 0 : 2;
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << '\n';
        return 1;
    }
}

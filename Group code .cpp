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

string vigenere(const string& s, const string& key, bool decrypt = false) {
    string out;
    for (size_t i = 0; i < s.size(); ++i) {
        int k = key[i % key.size()] - 'A';
        out += char('A' + mod26(s[i] - 'A' + (decrypt ? -k : k)));
    }
    return out;
}

string autokey(const string& s, const string& seed, bool decrypt = false) {
    string stream = seed;
    string out;
    for (size_t i = 0; i < s.size(); ++i) {
        int k = stream[i] - 'A';
        char result = char('A' + mod26(s[i] - 'A' + (decrypt ? -k : k)));
        out += result;
        // Extend with this layer's plaintext, not ciphertext.
        stream += decrypt ? result : s[i];
    }
    return out;
}

struct Matrix { int a, b, c, d; };
Matrix readMatrix() {
    istringstream in(readText("Matrix a b c d: "));
    Matrix k{};
    char extra;
    if (!(in >> k.a >> k.b >> k.c >> k.d) || (in >> extra))
        throw invalid_argument("Enter four integers.");
    return {mod26(k.a), mod26(k.b), mod26(k.c), mod26(k.d)};
}

Matrix inverse(Matrix k) {
    int det = mod26(k.a * k.d - k.b * k.c);
    if (gcd(det, 26) != 1)
        throw invalid_argument("Matrix is not invertible modulo 26.");
    int inv = 1;
    while (mod26(det * inv) != 1) ++inv;
    return {mod26(inv * k.d), mod26(-inv * k.b),
            mod26(-inv * k.c), mod26(inv * k.a)};
}

string hill(const string& s, Matrix k) {
    if (s.size() % 2 != 0) throw invalid_argument("Even length required.");
    string out;
    for (size_t i = 0; i < s.size(); i += 2) {
        int x = s[i] - 'A', y = s[i + 1] - 'A';
        out += char('A' + mod26(k.a * x + k.b * y));
        out += char('A' + mod26(k.c * x + k.d * y));
    }
    return out;
}

int main() {
    try {
        string raw = readText("Original phrase: ");
        string input = phrase(raw, true), meta = formatting(raw);
        int shift = shiftKey(readText("Caesar shift: "));
        string key = letters(readText("Vigenere keyword: "));
        string seed = letters(readText("Autokey seed: "));
        Matrix k = readMatrix(), inv = inverse(k);
        string l1 = caesar(input, shift);
        string l2 = vigenere(l1, key);
        string l3 = autokey(l2, seed);
        bool padded = l3.size() % 2 != 0;
        string l4 = hill(l3 + (padded ? "X" : ""), k);
        string d3 = hill(l4, inv);
        if (padded) d3.pop_back();
        string d2 = autokey(d3, seed, true);
        string d1 = vigenere(d2, key, true);
        string result = restore(caesar(d1, shift, true), meta);
        cout << "\nLayer 1: " << l1 << '\n';
        cout << "Layer 2: " << l2 << '\n';
        cout << "Layer 3: " << l3 << '\n';
        cout << "Padding count: " << padded << '\n';
        cout << "Layer 4: " << l4 << '\n';
        cout << "Recovered phrase: " << result << '\n';
        return result == raw ? 0 : 2;
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << '\n';
        return 1;
    }
}

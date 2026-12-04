#include <bits/stdc++.h>
using namespace std;
using num = long long;

bool solve(string input, num length) {
    for (num i = 0; i < length; ++i) {
        char c = input[i];
        num j = i;
        while (j < input.length()) {
            char n = input[j];
            if (c == '?') c = n;
            if (n != '?' && c != n) return false;
            j += length;
        }
    }
    return true;
}

num solve(string input) {
    for (num i = 1; i <= input.length(); ++i) if (solve(input, i)) return i;
    return -1;
}

int main() {
    num part1 = 0, part2 = 0;
    string line, barcode = "";
    while (getline(cin, line)) {
        barcode += line;
        part1 += solve(line);
    }
    part2 = solve(barcode);
    cout << "Part 1: " << part1 << endl;
    cout << "Part 2: " << part2 << endl;
    return 0;
}

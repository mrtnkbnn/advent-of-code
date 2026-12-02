#include <bits/stdc++.h>
using namespace std;
using num = long long;

num dist(char a, char b) {
    string pattern = "roygbv";
    auto from = pattern.find(a);
    auto to = pattern.find(b);
    if (from < to) return to - from;
    else return 6 - (from - to);
}

int main() {
    num part1 = 0, part2 = 0;
    string pattern = "roygbv", line;
    getline(cin, line);
    part1 += dist('r', line[0]);
    for (num i = 0; i < line.length() - 1; ++i) part1 += dist(line[i], line[i + 1]);
    string order = "rvbgyo";
    sort(line.begin(), line.end(), [&](char a, char b) { return order.find(a) < order.find(b); });
    part2 += dist('r', line[0]);
    for (num i = 0; i < line.length() - 1; ++i) part2 += dist(line[i], line[i + 1]);
    cout << "Part 1: " << part1 << endl;
    cout << "Part 2: " << part2 << endl;
    return 0;
}

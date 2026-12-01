#include <bits/stdc++.h>
using namespace std;
using num = long long;

int main() {
    num n, part1 = 1, part2 = 1;
    unordered_map<num, num> counts;
    while (cin >> n) ++counts[n];
    vector<pair<num, num>> sorted(counts.begin(), counts.end());
    sort(sorted.begin(), sorted.end(), [](auto a, auto b) { return a.second > b.second; });
    for (num i = 0; i < 3; ++i) part1 *= sorted[i].first;
    for (num i = 0; i < 3; ++i) part2 *= sorted[sorted.size() - 1 - i].first;
    cout << "Part 1: " << part1 << endl;
    cout << "Part 2: " << part2 << endl;
    return 0;
}

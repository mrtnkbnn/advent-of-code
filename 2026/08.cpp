#include <bits/stdc++.h>
using namespace std;
using num = long long;

string seed;
vector<num> ranges;

num find(num index) {
    if (index <= seed.length()) return index;
    auto it = upper_bound(ranges.begin(), ranges.end(), index);
    num end = *it;
    num step = distance(ranges.begin(), it);
    num next = step + (end - index - 1);
    return find(next);
}

int main() {
    string part1 = "", part2 = "";
    string line;
    getline(cin, line);
    seed = line.substr(6);
    getline(cin, line);
    num start = stoll(line.substr(16));
    getline(cin, line);
    num length = stoll(line.substr(17));
    num range = seed.length() + 1;
    ranges.push_back(range);
    num i = 1;
    while (range < start + length + 100000000000000) {
        ranges.push_back(range + i);
        range += i;
        ++i;
    }
    for (num i = start; i < start + length; ++i) {
        part1 += seed[find(i) - 1];
    }
    for (num i = start + 100000000000000; i < start + 100000000000000 + length; ++i) {
        part2 += seed[find(i) - 1];
    }
    cout << "Part 1: " << part1 << endl;
    cout << "Part 2: " << part2 << endl;
    return 0;
}

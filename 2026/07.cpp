#include <bits/stdc++.h>
using namespace std;
using num = long long;
using coord = pair<num, num>;

map<string, coord> pos;

pair<string, string> split(string input, string d) {
    auto it = input.find(d);
    return {input.substr(0, it), input.substr(it + d.size())};
}

int main() {
    num part1 = 0, part2 = 0;
    string line;
    vector<string> lines;
    while (getline(cin, line)) lines.push_back(line);
    num i = 0;
    while (true) {
        string s = lines[i];
        auto isAt = s.find(" is at ");
        auto isBetween = s.find(" is between ");
        if (isAt != string::npos) {
            auto s1 = split(s, " is at ");
            auto s2 = split(s1.second, ",");
            pos[s1.first] = {stoll(s2.first), stoll(s2.second)};
        } else if (isBetween != string::npos) {
            auto s1 = split(s, " is between ");
            auto s2 = split(s1.second, " and ");
            auto p1 = pos.find(s1.first);
            auto p2 = pos.find(s2.first);
            auto p3 = pos.find(s2.second);
            if (p1 == pos.end() && p2 != pos.end() && p3 != pos.end()) {
                auto c1 = pos[s2.first];
                auto c2 = pos[s2.second];
                pos[s1.first] = {(c1.first + c2.first) / 2, (c1.second + c2.second) / 2};
            } else if (p1 != pos.end() && p2 == pos.end() && p3 != pos.end()) {
                auto c1 = pos[s1.first];
                auto c2 = pos[s2.second];
                pos[s2.first] = {2 * c1.first - c2.first, 2 * c1.second - c2.second};
            } else if (p1 != pos.end() && p2 != pos.end() && p3 == pos.end()) {
                auto c1 = pos[s1.first];
                auto c2 = pos[s2.first];
                pos[s2.second] = {2 * c1.first - c2.first, 2 * c1.second - c2.second};
            }
        } else {
            auto s1 = split(s, " is ");
            auto s2 = split(s1.second, " from ");
            auto s3 = split(s2.first, ",");
            if (pos.find(s2.second) != pos.end()) {
                auto c1 = pos[s2.second];
                pos[s1.first] = {c1.first + stoll(s3.first), c1.second + stoll(s3.second)};
            } else if (pos.find(s1.first) != pos.end()) {
                auto c1 = pos[s1.first];
                pos[s2.second] = {c1.first + stoll(s3.first) * -1, c1.second + stoll(s3.second) * -1};
            }
        }
        if (pos.find("SHOVEL") != pos.end()) break;
        ++i;
        if (i == lines.size()) i = 0;
    }
    cout << "Part 1: " << pos["SHOVEL"].first << "," << pos["SHOVEL"].second << endl;
    return 0;
}

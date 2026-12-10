#include <bits/stdc++.h>
using namespace std;
using num = long long;
using coord = pair<num, num>;
vector<coord> dirs = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};

int main() {
    num part1 = 1, part2 = 1;
    string line;
    vector<string> block;
    vector<vector<string>> labs;
    while (getline(cin, line)) {
        block.push_back(line);
        if (line == "") {
            labs.push_back(block);
            block = {};
        }
    }
    labs.push_back(block);
    for (auto lab : labs) {
        map<coord, num> dists;
        vector<coord> robots;
        queue<coord> dq;
        for (num row = 0; row < lab.size(); ++row) {
            for (num col = 0; col < lab[row].length(); ++col) {
                if (lab[row][col] == '@') robots.push_back({row, col});
                if (lab[row][col] != 'S') continue;
                dists[{row, col}] = 0;
                dq.push({row, col});
            }
        }
        while (!dq.empty()) {
            auto cur = dq.front();
            dq.pop();
            for (auto dir : dirs) {
                coord next = {cur.first + dir.first, cur.second + dir.second};
                if (lab[next.first][next.second] == '#') continue;
                if (dists.find(next) != dists.end()) continue;
                dists[next] = dists[cur] + 1;
                dq.push(next);
            }
        }
        num sum = 0, limit = 0;
        for (auto robot : robots) {
            sum += dists[robot];
            limit = max(limit, dists[robot]);
        }
        part1 *= sum;
        num res = -1;
        while (res == -1) {
            set<vector<coord>> seen;
            seen.insert(robots);
            queue<pair<vector<coord>, num>> q;
            q.push({robots, 0});
            while (!q.empty() && res == -1) {
                auto cur = q.front();
                q.pop();
                for (auto dir : dirs) {
                    vector<coord> newRobots;
                    for (auto robot : cur.first) {
                        coord next = {robot.first + dir.first, robot.second + dir.second};
                        if (lab[next.first][next.second] == '#') newRobots.push_back(robot);
                        else newRobots.push_back(next);
                    }
                    if (seen.find(newRobots) != seen.end()) continue;
                    seen.insert(newRobots);
                    bool all = true;
                    num longest = 0;
                    for (auto robot : newRobots) {
                        if (lab[robot.first][robot.second] != 'S') all = false;
                        longest = max(longest, dists[robot]);
                    }
                    if (all) {
                        res = cur.second + 1;
                        break;
                    }
                    if (cur.second + 1 + longest > limit) continue;
                    q.push({newRobots, cur.second + 1});
                }
            }
            limit++;
        }
        part2 *= res;
    }
    cout << "Part 1: " << part1 << endl;
    cout << "Part 2: " << part2 << endl;
    return 0;
}

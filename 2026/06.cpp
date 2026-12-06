#include <bits/stdc++.h>
using namespace std;
using num = long long;
using coord = pair<num, num>;

map<num, unordered_set<num>> adj;
vector<vector<num>> grid;
unordered_set<num> placed;
map<num, coord> pos;

void place(num r, num c, num id) {
    grid[r][c] = id;
    placed.insert(id);
    pos[id] = {c, r};
}

coord transform(coord p, num rot, bool flip) {
    if (flip) p.first = -p.first;
    for (num i = 0; i < rot; ++i) p = {-p.second, p.first};
    return p;
}

int main() {
    num part1 = 0;
    string part2 = "", line;
    while (getline(cin, line)) {
        auto it = line.find('-');
        num a = stoll(line.substr(0, it));
        string b = line.substr(it + 1), c;
        stringstream ss(b);
        while (getline(ss, c, ',')) {
            num d = stoll(c);
            adj[a].insert(d);
            adj[d].insert(a);
        }
    }
    num n = sqrt(adj.size());
    grid = vector<vector<num>>(n, vector<num>(n, 0));
    for (auto p : adj) {
        if (p.second.size() == 2) {
            place(0, 0, p.first);
            break;
        }
    }
    for (num c = 1; c < n; ++c) {
        for (num next : adj[grid[0][c - 1]]) {
            if (placed.find(next) == placed.end() && adj[next].size() < 4) {
                place(0, c, next);
                break;
            }
        }
    }
    for (num r = 1; r < n; ++r) {
        for (num c = 0; c < n; ++c) {
            for (num next : adj[grid[r - 1][c]]) {
                if (placed.find(next) == placed.end()) {
                    place(r, c, next);
                    break;
                }
            }
        }
    }
    part1 = grid[n / 2][n / 2];
    bool example = adj.find(2026) == adj.end();
    map<num, coord> target = {{1, {47, 30}}, {2, {29, 59}}, {3, {56, 35}}};
    if (example) target = {{1, {11, 20}}, {2, {10, 22}}, {3, {12, 20}}};
    num find = example ? 7 : 2026;
    for (num rot = 0; rot < 4; ++rot) {
        for (bool flip : {false, true}) {
            coord t1 = transform(pos[1], rot, flip);
            num dx = target[1].first - t1.first, dy = target[1].second - t1.second;
            bool ok = true;
            for (auto p : target) {
                coord t = transform(pos[p.first], rot, flip);
                if (t.first + dx != p.second.first || t.second + dy != p.second.second) ok = false;
            }
            if (!ok) continue;
            coord t = transform(pos[find], rot, flip);
            part2 = to_string(t.first + dx) + "," + to_string(t.second + dy);
        }
    }
    cout << "Part 1: " << part1 << endl;
    cout << "Part 2: " << part2 << endl;
    return 0;
}

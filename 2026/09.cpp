#include <bits/stdc++.h>
using namespace std;
using num = long long;
using coord = pair<num, num>;
vector<coord> dirs = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};

map<char, vector<coord>> connects = {{'|', {{1, 0}, {-1, 0}}}, {'-', {{0, 1}, {0, -1}}}, {'F', {{0, 1}, {1, 0}}}, {'7', {{0, -1}, {1, 0}}}, {'L', {{0, 1}, {-1, 0}}}, {'J', {{0, -1}, {-1, 0}}}};
map<char, num> base = {{'|', 2}, {'-', 3}, {'F', 5}, {'7', 7}, {'L', 11}, {'J', 13}};

char fit(vector<coord> joins) {
    for (auto p : connects) {
        auto c = p.second;
        if (find(c.begin(), c.end(), joins[0]) != c.end() && find(c.begin(), c.end(), joins[1]) != c.end()) return p.first;
    }
    return '!';
}

num loop(vector<string> &board, coord start) {
    set<coord> visited = {start};
    queue<coord> q;
    q.push(start);
    while (!q.empty()) {
        coord cur = q.front();
        q.pop();
        for (coord dir : connects[board[cur.first][cur.second]]) {
            coord next = {cur.first + dir.first, cur.second + dir.second};
            if (visited.find(next) != visited.end()) continue;
            if (board[next.first][next.second] == '.') return -1;
            visited.insert(next);
            q.push(next);
        }
    }
    return visited.size();
}

bool fill(vector<string> &board, num expected) {
    while (true) {
        bool changed = false;
        for (num row = 0; row < board.size(); ++row) {
            for (num col = 0; col < board[0].length(); ++col) {
                if (board[row][col] != '.') continue;
                vector<coord> free, joins;
                for (coord dir : dirs) {
                    num r = row + dir.first, c = col + dir.second;
                    if (r < 0 || c < 0 || r >= board.size() || c >= board[0].length()) continue;
                    if (board[r][c] == '#') continue;
                    if (board[r][c] == '.') free.push_back(dir);
                    else {
                        char n = board[r][c];
                        coord rev = {dir.first * -1, dir.second * -1};
                        if (find(connects[n].begin(), connects[n].end(), rev) != connects[n].end()) {
                            joins.push_back(dir);
                        }
                    }
                }

                if (joins.size() > 2) return false;
                else if (joins.size() + free.size() < 2) return false;
                else if (joins.size() == 2) board[row][col] = fit(joins);
                else if (joins.size() == 1 && free.size() == 1) board[row][col] = fit({joins[0], free[0]});
                else if (free.size() == 2 && joins.size() == 0) board[row][col] = fit(free);
                else continue;

                changed = true;
                num l = loop(board, {row, col});
                if (l != -1 && l != expected) return false;
            }
        }
        if (!changed) break;
    }
    return true;
}

vector<string> solve(vector<string> board, coord start, num expected) {
    if (!fill(board, expected)) return {};
    for (num row = start.first; row < board.size(); ++row) {
        for (num col = (row == start.first ? start.second : 0); col < board[0].length(); ++col) {
            if (board[row][col] != '.') continue;
            vector<coord> free, joins;
            for (coord dir : dirs) {
                num r = row + dir.first, c = col + dir.second;
                if (r < 0 || c < 0 || r >= board.size() || c >= board[0].length()) continue;
                if (board[r][c] == '#') continue;
                if (board[r][c] == '.') free.push_back(dir);
                else {
                    char n = board[r][c];
                    coord rev = {dir.first * -1, dir.second * -1};
                    if (find(connects[n].begin(), connects[n].end(), rev) != connects[n].end()) {
                        joins.push_back(dir);
                    }
                }
            }

            for (auto p : connects) {
                coord c1 = p.second[0];
                coord c2 = p.second[1];
                if ((find(free.begin(), free.end(), c1) != free.end() || find(joins.begin(), joins.end(), c1) != joins.end()) && (find(free.begin(), free.end(), c2) != free.end() || find(joins.begin(), joins.end(), c2) != joins.end())) {
                    bool usesAllJoins = true;
                    for (coord j : joins) {
                        if (j != c1 && j != c2) usesAllJoins = false;
                    }
                    if (!usesAllJoins) continue;
                    vector<string> board2(board);
                    board2[row][col] = p.first;
                    num l = loop(board2, {row, col});
                    if (l != -1 && l != expected) continue;
                    vector<string> result = solve(board2, {row, col}, expected);
                    if (!result.empty()) return result;
                }
            }
            return {};
        }
    }
    if (loop(board, start) == expected) return board;
    return {};
}

num calc(vector<string> &board) {
    num res = 0;
    for (num row = 0; row < board.size(); ++row) {
        for (num col = 0; col < board[0].length(); ++col) {
            if (board[row][col] != '#' && board[row][col] != '.') res += base[board[row][col]] * (1 + row + (col * 1000));
        }
    }
    return res;
}

int main() {
    string line;
    vector<string> board;
    while (getline(cin, line)) board.push_back(line);
    num obs = 0;
    for (num row = 0; row < board.size(); ++row) {
        for (num col = 0; col < board[0].length(); ++col) {
            if (board[row][col] == '#') ++obs;
        }
    }
    num expected = board.size() * board[0].length() - obs;
    fill(board, expected);
    num part1 = calc(board);
    auto board2 = solve(board, {0, 0}, expected);
    num part2 = calc(board2);
    cout << "Part 1: " << part1 << endl;
    cout << "Part 2: " << part2 << endl;
    return 0;
}

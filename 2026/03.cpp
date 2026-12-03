#include <bits/stdc++.h>
using namespace std;
using num = long long;

int main() {
    num part1 = 0, part2 = 0;
    string line;
    vector<string> forest;
    while (getline(cin, line)) forest.push_back(line);
    for (num row = 0; row < forest.size(); ++row) {
        for (num col = 0; col < forest[row].length(); ++col) {
            if (forest[row][col] != '#') continue;
            for (num row2 = row; row2 < forest.size(); ++row2) {
                for (num col2 = col + 1; col2 < forest[row2].size(); ++col2) {
                    if (forest[row2][col2] != '#') continue;
                    num row3 = row2 + (col2 - col), col3 = col2 - (row2 - row);
                    num row4 = row3 - (row2 - row), col4 = col3 - (col2 - col);
                    if (col3 < forest.size() && col4 < forest.size() && col3 >= 0 && col4 >= 0 && row3 < forest.size() && row4 < forest.size() && row3 >= 0 && row4 >= 0 && forest[row3][col3] == '#' && forest[row4][col4] == '#') {
                        if (row == row2) ++part1;
                        ++part2;
                    }
                }
            }
        }
    }
    cout << "Part 1: " << part1 << endl;
    cout << "Part 2: " << part2 << endl;
    return 0;
}

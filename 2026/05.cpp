#include <bits/stdc++.h>
using namespace std;
using num = long long;

vector<string> buttons;
unordered_set<num> results1, results2;

void press1(num cur, num presses) {
    results1.insert(cur);
    if (presses == 3) return;
    for (auto button : buttons) {
        if (button == "bksp") {
            string s = to_string(cur);
            if (s.length() == 1) s = "0";
            else s = s.substr(0, s.length() - 1);
            press1(stoll(s), presses + 1);
        } else if (button == "oct") {
             stringstream ss;
             ss << oct << cur;
             num next = stoll(ss.str());
             press1(next, presses + 1);
        } else if (button.find("->") != string::npos) {
            string s = to_string(cur);
            replace(s.begin(), s.end(), button[0], button[button.length() - 1]);
            num next = stoll(s);
            press1(stoll(s), presses + 1);
        } else if (button[0] == '/') {
            num next = cur / stoll(button.substr(1));
            press1(cur / stoll(button.substr(1)), presses + 1);
        } else if (button[0] == '*') {
            num next = cur * stoll(button.substr(1));
            press1(cur * stoll(button.substr(1)), presses + 1);
        } else {
            num next = stoll(to_string(cur) + button);
            press1(stoll(to_string(cur) + button), presses + 1);
        }
    }
}

void press2(num cur) {
    if (results2.find(cur) != results2.end()) return;
    results2.insert(cur);
    for (auto button : buttons) {
        if (button == "bksp") {
            string s = to_string(cur);
            if (s.length() == 1) s = "0";
            else s = s.substr(0, s.length() - 1);
            press2(stoll(s));
        } else if (button == "oct") {
             stringstream ss;
             ss << oct << cur;
             num next = stoll(ss.str());
             if (next < 10000) press2(next);
        } else if (button.find("->") != string::npos) {
            string s = to_string(cur);
            replace(s.begin(), s.end(), button[0], button[button.length() - 1]);
            num next = stoll(s);
            if (next < 10000) press2(stoll(s));
        } else if (button[0] == '/') {
            num next = cur / stoll(button.substr(1));
            if (next < 10000) press2(cur / stoll(button.substr(1)));
        } else if (button[0] == '*') {
            num next = cur * stoll(button.substr(1));
            if (next < 10000) press2(cur * stoll(button.substr(1)));
        } else {
            num next = stoll(to_string(cur) + button);
            if (next < 10000) press2(stoll(to_string(cur) + button));
        }
    }
}

int main() {
    num part1 = 0, part2 = 0;
    string b;
    while (cin >> b) buttons.push_back(b.substr(1, b.length() - 2));
    press1(0, 0);
    press2(0);
    for (auto r : results1) part1 += r;
    for (auto r : results2) part2 += r;
    cout << "Part 1: " << part1 << endl;
    cout << "Part 2: " << part2 << endl;
    return 0;
}

#include <iostream>
#include <vector>
#include <map>
#include <set>
#include <string>
#include <algorithm>
#include <bits/stdc++.h>
#include <cassert>

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#include <ext/pb_ds/priority_queue.hpp>

#include <z3++.h>

#define pb push_back
using namespace std;
using ll = long long;
using lll = __int128;
using ld = long double;

#define pqueue priority_queue
#define int long long

const int mod = (int)(1e9+7);
const vector<vector<int>> dir = {{0, 1}, {1, 0}, {-1, 0}, {0, -1}};

bool valid(int x, int y, int n, int m) {
    return x >= 0 && x < n && y >= 0 && y < m;
}

ld pi = 3.1415926535897932384;

#define rep(i, a, b) for(int i = a; i < (b); ++i)
#define all(x) begin(x), end(x)
#define sz(x) (int)(x).size()
#define read(x) for(int i=0;i<x.size();i++)cin >> x[i];

typedef pair<int, int> pii;
typedef vector<int> vi;
typedef vector<vector<int>> vvi;

//int inf = 1e18;
void solve() {
    string line;
    z3::context c;
    z3::solver s(c);

    // Enable unsat core tracking to find conflicting lines
    z3::params p(c);
    p.set("unsat_core", true);
    s.set(p);

    int line_num = 0;
    while (getline(cin, line)) {
        line_num++;
        istringstream ss(line);
        vector<string> a;
        string temp;
        while (ss >> temp) a.pb(temp);
        if (a.empty()) continue; // Prevent crash on blank lines

        string tag = "line_" + to_string(line_num);

        if (line.find("is at") != string::npos) {
            int x = stoll(a[3].substr(0, a[3].find(",")));
            int y = stoll(a[3].substr(a[3].find(",") + 1));
            z3::expr sx = c.real_const((a[0] + "#").c_str());
            z3::expr sy = c.real_const((a[0] + "$").c_str());
            s.add(sx == c.real_val(x) && sy == c.real_val(y), tag.c_str());
        } 
        else if (line.find("from") != string::npos) {
            int x = stoll(a[2].substr(0, a[2].find(",")));
            int y = stoll(a[2].substr(a[2].find(",") + 1));
            z3::expr s1x = c.real_const((a[0] + "#").c_str());
            z3::expr s1y = c.real_const((a[0] + "$").c_str());
            z3::expr s2x = c.real_const((a[4] + "#").c_str());
            z3::expr s2y = c.real_const((a[4] + "$").c_str());
            s.add(s1x - c.real_val(x) == s2x && s1y - c.real_val(y) == s2y, tag.c_str());
        } 
        else {
            z3::expr s1x = c.real_const((a[0] + "#").c_str());
            z3::expr s1y = c.real_const((a[0] + "$").c_str());
            z3::expr s2x = c.real_const((a[3] + "#").c_str());
            z3::expr s2y = c.real_const((a[3] + "$").c_str());
            z3::expr s3x = c.real_const((a[5] + "#").c_str());
            z3::expr s3y = c.real_const((a[5] + "$").c_str());
            s.add(2 * s1x == s2x + s3x && 2 * s1y == s2y + s3y, tag.c_str());
        }
    }

    if (s.check() == z3::sat) {
        cout << "solvable hurray!" << endl;
        z3::model m = s.get_model();
        z3::expr tx = c.real_const("X#");
        z3::expr ty = c.real_const("X$");
        cout << "x = " << m.eval(tx) << "," << m.eval(ty) << endl;
    } else {
        cout << "GG - Conflicting lines: ";
        for (const auto& core_item : s.unsat_core()) {
            cout << core_item << " ";
        }
        cout << endl;
    }
}


/*
10867 12644

FCKWMG CF
*/



signed main() {

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    #ifndef ONLINE_JUDGE
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
    #endif

    int tc = 1;
    //cin >> tc;

    while(tc-- != 0)
        solve();

    return 0;
}
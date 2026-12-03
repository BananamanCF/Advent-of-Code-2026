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

int dis(int x1, int y1, int x2, int y2){
    return (x1-x2)*(x1-x2) + (y1-y2)*(y1-y2);
}

void solve() {
    ifstream cin("testCase.txt");

    vector<string> g;
    string line;
    while(cin >> line)g.pb(line);

    int cnt = 0;
    set<string> seen;
    int n = g.size(), m = g[0].size();
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            for(int x=i;x<n;x++){
                for(int y=j;y<m;y++){
                    if(i==x && j==y)continue;
                    //int d1 = dis(i, j, x, y);
                    if(g[x][y] != '#')continue;

                    int dx = x-i, dy = y-j;
                    if(!valid(x+dy, y-dx, n, m) || !valid(i+dy, j-dx, n, m))continue;

                    // if(g[x][y] == '#' && g[i][j] == '#')
                    //    cout << i << " " << j << "   " << x << " " << y << "   " << x+dy << " " << y-dx << endl;
                    if(g[i][j] == '#' && g[x][y] == '#' && g[x+dy][y-dx] == '#' && g[i+dy][j-dx] == '#'){
                        vector<string> temp;
                        temp.pb(to_string(i) + ":" + to_string(j));
                        temp.pb(to_string(x) + ":" + to_string(y));
                        temp.pb(to_string(x+dy) + ":" + to_string(y-dx));
                        temp.pb(to_string(i+dy) + ":" + to_string(j-dx));
                        sort(all(temp));
                        string key = temp[0] + ";" + temp[1] + ";" + temp[2] + ";" + temp[3];
                        if(seen.find(key) == seen.end()){
                            cnt++;
                            seen.insert(key);
                        }
                    }

                }
            }
        }
    }
    cout << cnt << endl;
}

/*
*/



signed main() {

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int tc = 1;
    //cin >> tc;

    while(tc-- != 0)
        solve();

    return 0;
}
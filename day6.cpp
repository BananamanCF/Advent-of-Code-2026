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

int minDis(int node, int tar, map<int, vi>& g){
    queue<pii> q;
    q.push({node, 0});
    set<int> seen;
    seen.insert(node);
    while(!q.empty()){
        pii cur = q.front();q.pop();
        if(cur.first == tar)return cur.second;
        
        for(int nei : g[cur.first]){
            if(seen.find(nei) == seen.end()){
                seen.insert(nei);
                q.push({nei, cur.second+1});
            }
        }
    }
    return -1;
}


void solve() {
    
    string line;

    map<int, vi> g;
    map<int, int> deg;

    set<string> test;

    while(getline(cin, line)){
        int u = stoi(line.substr(0, line.find("-")));
        line = line.substr(line.find("-")+1);
        while(line.size() > 0){
            int v = stoi(line.substr(0, line.find(",")));

            if(line.find(",") == string::npos)line = "";
            else line = line.substr(line.find(",")+1);

            g[u].pb(v);
            g[v].pb(u);
            deg[v]++;
            deg[u]++;
            
        }
    }

    int tot = g.size();
    int side = round(sqrt(tot));

    int a = 0;
    vi temp;
    for(auto p : g){
        int node = p.first;
        if(deg[node] == 2){
            temp.pb(node);
            a = node;
        }
    }
    int c1 = 756, c2 = 1635, c3 = 1254;

    int dis1 = minDis(c1, 2026, g);
    int dis2 = minDis(c2, 2026, g);
    int dis3 = minDis(c3, 2026, g);

    cout << c1 << " " << c2 << " " << c3 << "   " << temp[3] << endl;
    cout << dis1 << " " << dis2 << " " << dis3 << endl;



    cout << minDis(756, 1, g) << "  pls" << endl;
    cout << minDis(857, 1, g) << "  pls" << endl;
    cout << minDis(1635, 1, g) << "  pls" << endl;
    cout << minDis(1254, 1, g) << "  pls" << endl;
    cout << minDis(756, 3, g) << "  ok" << endl;
    cout << minDis(857, 3, g) << "  ok" << endl;
    cout << minDis(1635, 3, g) << "  ok" << endl;
    cout << minDis(1254, 3, g) << "  ok" << endl;
    
    int x1 = (minDis(1635, 1, g) + minDis(756, 1, g) - side) / 2;
    int y1 = (minDis(857, 1, g) + minDis(756, 1, g) - side) / 2;
    cout << x1 << " : " << y1 << endl;
    int x2 = (minDis(1635, 2, g) + minDis(756, 2, g) - side) / 2;
    int y2 = (minDis(857, 2, g) + minDis(756, 2, g) - side) / 2;
    cout << x2 << " : " << y2 << endl;
    int x3 = (minDis(1635, 3, g) + minDis(756, 3, g) - side) / 2;
    int y3 = (minDis(857, 3, g) + minDis(756, 3, g) - side) / 2;
    cout << x3 << " : " << y3 << endl;

    int x2026 = (minDis(1635, 2026, g) + minDis(756, 2026, g) - side) / 2;
    int y2026 = (minDis(857, 2026, g) + minDis(756, 2026, g) - side) / 2;

    cout << x2026 << " " << y2026 << endl;
    cout << x2026+(47-x1) << " " << y2026+(30-y1) << endl;
}

/*
*/



signed main() {

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    // #ifndef ONLINE_JUDGE
    //     freopen("input.txt", "r", stdin);
    //     freopen("output.txt", "w", stdout);
    // #endif

    int tc = 1;
    //cin >> tc;

    while(tc-- != 0)
        solve();

    return 0;
}

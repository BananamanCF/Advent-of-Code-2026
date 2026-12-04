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

    int ans = 0;

    string line;
    string line2 = "";
    while(cin >> line){
        int n = line.size();
        line2 += line;
    }
    line = line2;
    int n = line2.size();

    for(int i=0;i<n;i++){
        string s = line.substr(0, i+1);
        int m = s.size();

        bool f = true;
        for(int j=0;j<n;j+=m){
            for(int k=0;k<m;k++){
                if(j+k >= n)break;
                if(s[k] == line[j+k])continue;


                if(s[k] == '?')s[k] = line[j+k];
                else if(line[j+k] != '?'){
                    //cout << "bad at j = " << j << "  and k = " << k << "   " << i << "     " << s << endl;
                    f = false;
                }
            }
        }
        if(f){
            //cout << line << "   " << i+1 << endl;
            ans += i+1;
            break;
        }
    }

    cout << ans << endl;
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
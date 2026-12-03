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

void solve() {
    ifstream cin("testCase.txt");

    string s;cin >> s;

    int ans = 0;

    map<int, int> m;
    
    for(char& c : s){
        if(c == 'r')c = '1';
        if(c == 'o')c = '2';
        if(c == 'y')c = '3';
        if(c == 'g')c = '4';
        if(c == 'b')c = '5';
        if(c == 'v')c = '6';

        m[c-'0']++;
    }

    string t = "";
    for(int i=0;i<m[1];i++)t += '1';
    for(int i=0;i<m[6];i++)t += '6';
    for(int i=0;i<m[5];i++)t += '5';
    for(int i=0;i<m[4];i++)t += '4';
    for(int i=0;i<m[3];i++)t += '3';
    for(int i=0;i<m[2];i++)t += '2';

    s = t;

    char prev = '1';
    for(char c : s){
        if(c > prev)ans += c-prev;
        else ans += '6'-prev + c - '0';
        prev = c;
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
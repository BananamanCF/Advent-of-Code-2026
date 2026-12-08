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

int rec = 0;

// char f(string& seed, int len, int n, int pos){

//     while(!stack.empty()){
//         cout << len << endl;
//         rec++;
//         if(pos <= seed.size())return seed[pos-1];

//         if(len-n >= pos)return f(seed, len-n, n-1, pos);

//         return f(seed, len-n, n-1, n + (len-pos));
//     }
// }
char f2(string& seed, int len, int n, int pos){
    while(pos > seed.size()){

        if(len - n >= pos){
            len-=n;
            n--;
        }
        else{
            pos = n + (len - pos);
            len-=n;
            n-=1;
        }
    }
    return seed[pos-1];
}

void solve() {
    string gar;
    cin >> gar;

    string seed;cin >> seed;
    cin >> gar >> gar;
    int start;cin >> start;
    cin >> gar >> gar;
    int len;cin >> len;

    start += 100000000000000LL;

    //start += 200000000LL;

    int tar = seed.size(), n = 0;
    while(tar <= start + len){
        tar += n+1;
        n++;
    }
    cout << tar << " " << n << endl;

    string ans = "";
    //cout << f2(seed, 71, 11, 60) << endl;
    for(int i=start;i<start+len;i++){
        //cout << i << endl;
        ans += f2(seed, tar, n, i);
    }
    cout << "Recursive calls " << rec << endl;
    cout << ans << endl;
    
}

/*
12345 6 78 912 3456
abcde a cb edc caed
5 + 1 + 2

10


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
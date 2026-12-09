#include <iostream>
#include <vector>
#include <map>
#include <set>
#include <string>
#include <algorithm>
#include <bits/stdc++.h>
#include <cassert>

#define pb push_back
using namespace std;
using ll = long long;
using lll = __int128;
using ld = long double;

#define pqueue priority_queue
#define int long long

const int mod = (int)(1e9+7);

ld pi = 3.1415926535897932384;

#define rep(i, a, b) for(int i = a; i < (b); ++i)
#define all(x) begin(x), end(x)
#define sz(x) (int)(x).size()
#define read(x) for(int i=0;i<x.size();i++)cin >> x[i];

typedef pair<int, int> pii;
typedef vector<int> vi;
typedef vector<vector<int>> vvi;

const int N = 1e6+10;


vector<ll> fac, invFac;
int n, m;

ll pow(ll a, ll b, ll mod){
    ll res = 1;
    while(b){
        if(b & 1) res = res * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return res;
}
bool val(int x, int y, vector<string>& a) {
    return x >= 0 && x < n && y >= 0 && y < m && a[x][y] != '#';
}
const vector<vector<int>> dir = {{0, 1}, {1, 0}, {-1, 0}, {0, -1}};

//right, down, up, left

// bool backTrack(int d, int x, int y, int rem, vector<string>& a){
//     if(rem == 0)return true;

//     int nx = x + d[0];
//     int ny = y + d[1];
//     if(!val(nx, ny))return false;
//     bool ans = false;

//     if(a[i][j] == '|'){
//         if(a[nx][ny] == '7' || a[nx][ny] == 'F' || a[nx][ny] == '-')return false;
//     }
//     else if(a[i][j] == '-'){
//         if(a[nx][ny] == '7' || a[nx][ny] == 'F' || a[nx][ny] == '-')return false;
//     }
//     else if(a[i][j] == 'F'){
//         if(a[nx][ny] == '7' || a[nx][ny] == 'F' || a[nx][ny] == '-')return false;
//     }
//     else if(a[i][j] == '7'){
//         if(a[nx][ny] == '7' || a[nx][ny] == 'F' || a[nx][ny] == '-')return false;
//     }
//     else if(a[i][j] == 'L'){
//         if(a[nx][ny] == '7' || a[nx][ny] == 'F' || a[nx][ny] == '-')return false;
//     }
//     else if(a[i][j] == 'J'){
//         if(a[nx][ny] == '7' || a[nx][ny] == 'F' || a[nx][ny] == '-')return false;
//     }
// }


void solve() {
    string line;
    vector<string> a;
    while(cin >> line)a.pb(line);
    n = a.size();
    m = a[0].size();

    vector<vector<vector<bool>>> valDir(n, vector<vector<bool>>(m, vector<bool>(4, true)));

    for(int step=0;step<200;step++){
        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                if(a[i][j] != '.')continue;
                int v = 0, v2=0;
                for(int k=0;k<4;k++){
                    vector<int> d = dir[k];
                    int nx = i + d[0];
                    int ny = j + d[1];
                    if(val(nx, ny, a) && valDir[i][j][k])v++;

                    if(val(nx, ny, a) && a[nx][ny] != '.' && valDir[i][j][k])v2++;
                }
                

                if(v != 2 && v2 != 2)continue;
                if(v2 == 2){
                    for(int k=0;k<4;k++){
                        vector<int> d = dir[k];
                        int nx = i + d[0];
                        int ny = j + d[1];
                        if(val(nx, ny, a) && a[nx][ny] == '.')valDir[i][j][k] = false;
                    }
                }

                //right, down, up, left
                if(val(i-1, j, a) && val(i+1, j, a) && valDir[i][j][1] && valDir[i][j][2]){
                    a[i][j] = '|';
                    if(val(i, j-1, a))valDir[i][j-1][0] = false;
                    if(val(i, j+1, a))valDir[i][j+1][3] = false;
                }
                else if(val(i, j-1, a) && val(i, j+1, a) && valDir[i][j][0] && valDir[i][j][3]){
                    a[i][j] = '-';
                    if(val(i+1, j, a))valDir[i+1][j][2] = false;
                    if(val(i-1, j, a))valDir[i-1][j][1] = false;
                }
                else if(val(i+1, j, a) && val(i, j+1, a) && valDir[i][j][0] && valDir[i][j][1]){
                    a[i][j] = 'F';
                    if(val(i-1, j, a))valDir[i-1][j][1] = false;
                    if(val(i, j-1, a))valDir[i][j-1][0] = false;
                }
                else if(val(i, j-1, a) && val(i+1, j, a) && valDir[i][j][1] && valDir[i][j][3]){
                    a[i][j] = '7';
                    if(val(i, j+1, a))valDir[i][j+1][3] = false;
                    if(val(i-1, j, a))valDir[i-1][j][1] = false;
                }
                else if(val(i-1, j, a) && val(i, j+1, a) && valDir[i][j][0] && valDir[i][j][2]){
                    a[i][j] = 'L';
                    if(val(i+1, j, a))valDir[i+1][j][2] = false;
                    if(val(i, j-1, a))valDir[i][j-1][0] = false;
                }
                else if(val(i-1, j, a) && val(i, j-1, a) && valDir[i][j][2] && valDir[i][j][3]){
                    a[i][j] = 'J';
                    if(val(i+1, j, a))valDir[i+1][j][2] = false;
                    if(val(i, j+1, a))valDir[i][j+1][3] = false;
                }
            }
        }
    }
    int cost = 0;
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            int mult = 0;
            if(a[i][j] == '|')mult = 2;
            else if(a[i][j] == '-')mult = 3;
            else if(a[i][j] == 'F')mult = 5;
            else if(a[i][j] == '7')mult = 7;
            else if(a[i][j] == 'L')mult = 11;
            else if(a[i][j] == 'J')mult = 13;
            cost += mult * (1 + i + 1000*j);
        }
    }
    cout << cost << endl;

    for(string g : a){
        cout << g << endl;
    }
}


/*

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

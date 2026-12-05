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

int f(int x, string but){

    int n = but.size();
    if(but.find("*") != string::npos){
        int num = stoi(but.substr(2, n-3));

        int p = x*num;
        if(p > 9999)return x;
        return p;
    }
    else if(but.find("/") != string::npos){
        int num = stoi(but.substr(2, n-3));

        int p = x/num;
        if(p > 9999)return x;
        return p;
    }
    else if(but.find("->") != string::npos){
        int id = but.find("->");
        int x1 = stoi(but.substr(1, id-1));
        int x2 = stoi(but.substr(id+2, n-(id-1)-4));

        string s = to_string(x);
        for(char& c : s){
            if(c == '0'+x1)
                c = ('0' + x2);
        }
        int p = stoll(s);
        if(p > 9999)return x;
        return p;
    }
    else if(but.find("oct") != string::npos){
        stringstream ss;
        ss << std::oct << x;
        string oct = ss.str();
        int p = stoll(oct);
        if(p > 9999)return x;
        return p;
    }
    else if(but.find("bksp") != string::npos){
        if(x<=9)return 0;
        string s = to_string(x);
        int p = stoll(s.substr(0, s.size()-1));
        if(p > 9999)return x;
        return p;
    }
    else{
        int num = stoll(but.substr(1, but.size()-2));
        int p = stoll(to_string(x) + to_string(num));
        if(p > 9999)return x;
        return p;
    }

}

vector<vector<bool>> seen;
set<int> st;
void g(int num, int amt, vector<string>& buttons){
    st.insert(num);
    if(amt >= 100)return;

    if(seen[num][amt])return;
    seen[num][amt] = true;

    int sum = 0;

    for(string b : buttons){
        g(f(num, b), amt+1, buttons);
    }
}

void solve() {
    vector<string> a;
    string s;
    while(cin >> s)a.pb(s);

    seen.assign(10000, vector<bool>(1001, false));

    g(0, 0, a);
    int sum = 0;
    for(int x : st)sum += x;

    cout << sum << endl;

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
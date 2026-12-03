#include<bits/stdc++.h>

#define forn(i,n) for(int i = 0; i < int(n); i++)
#define sz(c) (int)c.size()

using namespace std;

int const INF = 2e9;

int main() {
    string s; cin >> s;

    int tot = 0;
    forn(i,sz(s)) tot += (s[i] == '1');

    int on = 0;
    int maxi = -INF, mini = INF;
    forn(i,sz(s)) {
        on += (s[i] == '1');
        tot -= (s[i] == '1');
        
        int cur = 0;
        if (i&1) {
            cur += tot;
            cur += i+1-on;
        }
        else {
            cur += (sz(s)-i-1)-tot;
            cur += on;
        }

        mini = min(mini,cur);
        maxi = max(maxi,cur);
    }

    cout << mini << ' ' << maxi << '\n';

    return 0;
}
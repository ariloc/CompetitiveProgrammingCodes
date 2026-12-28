#include<bits/stdc++.h>
#include<cassert>

#define forn(i,n) for(int i = 0; i < int(n); i++)
#define forsn(i,s,n) for(int i = int(s); i < int(n); i++)
#define dforn(i,n) for(int i = int(n)-1; i >= 0; i--)
#define dforsn(i,s,n) for(int i = int(n)-1; i >= int(s); i--)
#define fst first
#define snd second
#define pb push_back
#define sz(c) ((int)c.size())
#define all(c) (c).begin(),(c).end()
#define FAST_IO ios::sync_with_stdio(false);cin.tie(nullptr)

using namespace std;
typedef vector<int> vi;
typedef long long ll;
typedef pair<int,int> ii;
typedef long double ld;
typedef pair<ll,ll> pll;
typedef __int128 bint;

int compare (pll a, pll b) {
    bint x = a.fst*(bint)b.snd, y = a.snd*(bint)b.fst;
    if (x > y) return -1;
    if (x == y) return 0;
    return 1;
}

vector<int> llamadas(vector<int> &a) {
    int n = sz(a);
    sort(all(a));
    pll coc = {0,1};
    ll made = 0;
    a.pb(a.back()+1); // dummy
    vi rta;
    forn(i,sz(a)) {
        if (i && a[i] != a[i-1]) {
            pll cur = {i,made+(n-i)*(ll)a[i-1]};
            if (compare(cur,coc) < 0) {
                rta.clear();
                coc = cur;
            }
            if (compare(cur,coc) == 0) rta.pb(a[i-1]);
        }
        made += a[i];
    }
    return rta;
}

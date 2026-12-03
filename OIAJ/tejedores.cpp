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

ll const MAXT = 1e12;

bool posib (vi &t, ll mid, int k) {
    ll acc = 0;
    forn(i,sz(t)) {
        if (acc+t[i] > mid) acc = 0, --k;
        if (!k) return false;
        acc += t[i];
    }
    return true;
}

long long tejedores(int K, vector<int> &t) {
    ll lo = *max_element(all(t))-1, hi = MAXT;
    while (hi-lo > 1) {
        ll mid = (hi+lo)/2LL;
        if (posib(t,mid,K)) hi = mid;
        else lo = mid;
    }
    return hi;
}

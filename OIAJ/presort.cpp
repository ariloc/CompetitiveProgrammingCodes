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

int const MAXN = 1e5+5;
int const MAXST = 1<<(32-__builtin_clz(MAXN));

struct mon {
    int maxi,id;
    mon(){maxi = id = -1;}
    mon(int a, int b):maxi(a),id(b){}

    mon operator+ (const mon &o) const {
        if (maxi > o.maxi) return *this;
        return o;
    }
};

int N;
mon ST[2*MAXST];

mon query(int l, int r) {
    mon rta;
    for (l += N, r += N; l < r; l /= 2, r /= 2) {
        if (l&1) rta = (rta+ST[l++]);
        if (r&1) rta = (rta+ST[--r]);
    }
    return rta;
}

vi pre;

void go(int l, int r) {
    mon aux = query(l,r);
    pre.pb(aux.maxi);
    if (r-l <= 1) return;
    if (aux.id > l) go(l,aux.id);
    if (aux.id+1 < r) go(aux.id+1,r);
}

vector<int> presort(vector<int> &inorder) {
    N = 1<<(32-__builtin_clz(sz(inorder)));
    forn(i,sz(inorder)) ST[i+N] = mon(inorder[i],i);
    dforsn(i,1,N) ST[i] = ST[2*i] + ST[2*i+1];
    go(0,sz(inorder));
    return pre;
}

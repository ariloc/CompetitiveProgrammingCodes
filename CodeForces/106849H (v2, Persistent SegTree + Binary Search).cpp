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

int const MAXN = 2e5+5;
int const MAXH = 2e9+20;
ll const MAXY = 1e18 + 1e9 + 5;

#define oper(a,b) a+b
#define NEUT 0
struct STree {
	vector<int> st, L, R; int n,rt;
	STree(int n): st(1,NEUT),L(1,0),R(1,0),n(n),rt(0){}
	int new_node(int v, int l=0, int r=0){
		int ks=sz(st);
		st.pb(v);L.pb(l);R.pb(r);
		return ks;
	}
	int upd(int k, int s, int e, int p, int v){
		int ks=new_node(st[k],L[k],R[k]);
		if(s+1==e){st[ks]+=v;return ks;}
		int m=(s+e)/2,ps;
		if(p<m)ps=upd(L[ks],s,m,p,v),L[ks]=ps;
		else ps=upd(R[ks],m,e,p,v),R[ks]=ps;
		st[ks]=oper(st[L[ks]],st[R[ks]]);
		return ks;
	}
	int query(int k, int s, int e, int a, int b){
		if(e<=a||b<=s)return NEUT;
		if(a<=s&&e<=b)return st[k];
		int m=(s+e)/2;
		return oper(query(L[k],s,m,a,b),query(R[k],m,e,a,b));
	}
	int upd(int k, int p, int v){return rt=upd(k,0,n,p,v);}
	int upd(int p, int v){return upd(rt,p,v);} // update on last root
	int query(int k,int a, int b){return query(k,0,n,a,b);};
};

typedef pair<ll,ll> pll;
pll plant[MAXN];

int main() {
    FAST_IO;

    int n; cin >> n;

    forn(i,n) {
        int y,h; cin >> y >> h;
        plant[i] = {y,h};
    }

    sort(plant,plant+n);

    STree rmq(MAXN);

    vector<ll> hei,hei2;
    int off = plant[0].fst;
    forn(i,n) {
        if (i) off += plant[i].fst-plant[i-1].fst;
        hei.pb(plant[i].snd-off);
    }
    hei2 = hei;
    sort(all(hei));
    hei.erase(unique(all(hei)),hei.end());

    vi vers;
    forn(i,n) vers.pb(rmq.upd(lower_bound(all(hei),hei2[i])-hei.begin(),1));

    int q; cin >> q;
    forn(_,q) {
        int k; ll v; cin >> k >> v;
        
        ll lo = 0, hi = MAXY;
        while (hi-lo > 1) {
            ll mid = (hi+lo)/2LL;
            int idx = upper_bound(plant,plant+n,(pll){mid+1,-1})-plant-1;
            if (idx < 0) {lo = mid; continue;}

            int idx2 = lower_bound(all(hei),v-mid)-hei.begin();
            int cnt = rmq.query(vers[idx],idx2,n);
            if (cnt >= k) hi = mid;
            else lo = mid;
        }

        cout << hi << '\n';
    }

    return 0;
}

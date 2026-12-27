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
int const INF = 2e9;

#define oper max
#define NEUT {-INF,-1}
struct STree {
	vector<ii> st;int n;
	STree(int n): st(4*n+5,NEUT), n(n) {}
	void upd(int k, int s, int e, int p, ii v){
		if(s+1==e){st[k]=v;return;}
		int m=(s+e)/2;
		if(p<m)upd(2*k,s,m,p,v);
		else upd(2*k+1,m,e,p,v);
		st[k]=oper(st[2*k],st[2*k+1]);
	}
	ii query(int k, int s, int e, int a, int b){
		if(s>=b||e<=a)return NEUT;
		if(s>=a&&e<=b)return st[k];
		int m=(s+e)/2;
		return oper(query(2*k,s,m,a,b),query(2*k+1,m,e,a,b));
	}
	void upd(int p, ii v){upd(1,0,n,p,v);}
	ii query(int a, int b){return query(1,0,n,a,b);}
}; // usage: STree rmq(n);rmq.init(x);rmq.upd(i,v);rmq.query(s,e);

int arr[MAXN];

map<int,set<ii>> rang;

struct que {
    int typ,p,v,id;
};

int main() {
    FAST_IO;

    int t; cin >> t;
    forn(_,t) {
        int n,q; cin >> n >> q;

        rang.clear();
        vi pts;

        vector<que> queries;
        forn(i,n) {
            cin >> arr[i];
            pts.pb(arr[i]);
        }
        forn(i,q) {
            int typ; cin >> typ;
            if (typ == 1) {
                int p,v; cin >> p >> v; --p;
                queries.pb({typ,p,v,i});
                pts.pb(v);
            }
            else {
                int x; cin >> x;
                queries.pb({typ,-1,x,i});
                pts.pb(x);
            }
        }

        sort(all(pts));
        pts.erase(unique(all(pts)),pts.end());

        auto update = [&](int &x) {
            x = lower_bound(all(pts),x)-pts.begin();
        };

        forn(i,n) update(arr[i]);
        forn(i,q) update(queries[i].v);

        forn(i,n-1) rang[min(arr[i],arr[i+1])].insert({max(arr[i],arr[i+1]),i});

        STree rmq(sz(pts));
        for (auto &i : rang) {
            auto it = i.snd.rbegin();
            rmq.upd(i.fst,*it);
        }

        auto del = [&](int p) {
            int mini = min(arr[p],arr[p+1]), maxi = max(arr[p],arr[p+1]);
            auto &se = rang[mini];
            se.erase({maxi,p});
            if (se.empty()) rmq.upd(mini,NEUT);
            else rmq.upd(mini,*se.rbegin());
        };

        auto add = [&](int p) {
            int mini = min(arr[p],arr[p+1]), maxi = max(arr[p],arr[p+1]);
            auto &se2 = rang[mini];
            se2.insert({maxi,p});
            rmq.upd(mini,*se2.rbegin());
        };

        forn(i,q) {
            auto [typ,p,v,id] = queries[i];
            if (typ == 1) {
                if (p+1 < n) del(p);
                if (p-1 >= 0) del(p-1);

                arr[p] = v;
                if (p+1 < n) add(p);
                if (p-1 >= 0) add(p-1);
            }
            else {
                int x = v;
                ii auxi = rmq.query(0,x+1);
                if (auxi.fst >= x) cout << auxi.snd+1 << '\n';
                else cout << "-1\n";
            }
        }
    }

    return 0;
}

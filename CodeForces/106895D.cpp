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

int const MAXN = 6e5+5;
int const INF = 2e9;

vector<ii> ev[MAXN][2];
vector<ii> contrib[MAXN];

int main() {
    FAST_IO;

    int t; cin >> t;
    forn(_,t) {
        int n,d,h; cin >> n >> d >> h;

        vi pts;
        vector<pair<ii,int>> rang;
        forn(i,n) {
            int l,r,s; cin >> l >> r >> s;
            rang.pb({{l,r},s});
            pts.pb(l);
            pts.pb(r);
        }
        rang.pb({{0,d},h});
        pts.pb(0);
        pts.pb(d);

        sort(all(pts));
        pts.erase(unique(all(pts)),pts.end());
    
        auto update = [&](int &x) {
            x = lower_bound(all(pts),x)-pts.begin();
        };

        for (auto &i : rang) {
            update(i.fst.fst);
            update(i.fst.snd);
        }

        forn(i,sz(rang)) {
            pair<ii,int> au = rang[i];
            ev[au.fst.fst][0].pb({au.snd,i});
            ev[au.fst.snd][1].pb({au.snd,i});
        }

        set<ii> act;
        ld tim = 0;
        int prv = pts[0];
        forsn(i,1,sz(pts)) {
            for (auto &j : ev[i-1][1]) act.erase(j);
            for (auto &j : ev[i-1][0]) act.insert(j);
            int dif = pts[i]-prv;
            tim += dif/(ld)(*act.begin()).fst;
            if (sz(act) > 1) {
                ii a = *act.begin(), b = *next(act.begin());
                if (a.fst != b.fst) 
                    contrib[a.snd].pb({dif,b.fst});
            }
            prv = pts[i];
        }

        ld mini = tim;
        forn(i,n) {
            ll s = 0; ld ot = 0;
            for (auto &j : contrib[i]) s += j.fst, ot += j.fst/(ld)j.snd;
            ld cur = s / (ld)rang[i].snd;
            mini = min(mini,tim-cur+ot);
        }

        cout << fixed << setprecision(12) << mini << '\n';

        forn(i,sz(rang)) contrib[i].clear();
        forn(i,sz(pts)) ev[i][0].clear(), ev[i][1].clear();
    }

    return 0;
}

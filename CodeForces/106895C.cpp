#include <bits/stdc++.h>

#define forn(i,n) for(int i = 0; i < int(n); i++)
#define forsn(i,s,n) for(int i = int(s); i < int(n); i++)
#define fst first
#define snd second
#define pb push_back
#define sz(c) (int)(c).size()
#define all(c) (c).begin(),(c).end()
#define FAST_IO ios::sync_with_stdio(false);cin.tie(nullptr);

using namespace std;
typedef pair<int,int> ii;
typedef vector<int> vi;

int const MAXN = 3e5+5;

ii gue[MAXN];
int deg[MAXN];
map<ii,int> ok;

int main() {
    FAST_IO;

    int t; cin >> t;
    forn(_,t) {
        int n; cin >> n;

        forn(i,n) deg[i] = 0;
        ok.clear();

        forn(i,n) {
            cin >> gue[i].fst >> gue[i].snd, --gue[i].fst, --gue[i].snd;
            if (gue[i].fst > gue[i].snd) swap(gue[i].fst,gue[i].snd);
        }
        forn(i,n) {
            deg[gue[i].fst]++;
            deg[gue[i].snd]++;
            ok[{gue[i].fst,gue[i].snd}]++;
        }

        vector<ii> rta;
        forn(i,n) {
            ii cur = gue[i];
            if (deg[cur.fst] + deg[cur.snd] == n-1 && ok[{cur.fst,cur.snd}] == 1 &&
                gue[cur.fst].fst != cur.snd && gue[cur.fst].snd != cur.snd &&
                gue[cur.snd].fst != cur.fst && gue[cur.snd].snd != cur.fst)
                rta.pb(cur);
        }

        sort(all(rta));

        cout << sz(rta) << '\n';
        for (auto &i : rta) cout << i.fst+1 << ' ' << i.snd+1 << '\n';
    }

    return 0;
}

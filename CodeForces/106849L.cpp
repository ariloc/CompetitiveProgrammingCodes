#include<bits/stdc++.h>

#define forn(i,n) for(int i = 0; i < int(n); i++)
#define dforn(i,n) for(int i = int(n)-1; i >= 0; i--)
#define forsn(i,s,n) for(int i = int(s); i < int(n); i++)
#define dforsn(i,s,n) for(int i = int(n)-1; i >= 0; i--)
#define fst first
#define snd second
#define pb push_back
#define all(c) (c).begin(),(c).end()
#define sz(c) (int)c.size()
#define FAST_IO ios::sync_with_stdio(false);cin.tie(nullptr);

using namespace std;
typedef vector<int> vi;
typedef pair<int,int> ii;
typedef long long ll;
typedef pair<int,ll> pll;

ll const INF = 2e9;
int const MAXN = 2e5+5;

vi G[MAXN];
int watch[MAXN];
bitset<MAXN> done;
pll rta = {INF,0};

ii dfs(int st, int prof = 0) {
    done[st] = true;

    ii cur = {INF,0};
    vector<ii> bra;
    if (watch[st]) {
        cur = {prof,1};
        bra.pb(cur);
    }
    for (auto &i : G[st]) {
        if (!done[i]) {
            ii auxi = dfs(i,prof+1);

            if (auxi.snd <= 0) continue;

            if (auxi.fst < cur.fst) cur = auxi;
            else if (auxi.fst == cur.fst) cur.snd += auxi.snd;

            bra.pb(auxi);
        }
    }

    sort(all(bra));

    if (sz(bra) >= 2) {
        int min1 = bra[0].fst, min2 = bra[1].fst;
        int acc1 = 0, acc2 = 0;
        for (auto &i : bra) {
            if (i.fst == min1) acc1 += i.snd;
            if (i.fst == min2) acc2 += i.snd;
        }
        pll comp = {INF,0};
        if (min1 != min2) comp = {min1+min2-2*prof, acc1*(ll)acc2};
        else {
            comp.fst = min1 + min2 - 2*prof;
            int acc = 0;
            for (auto &i : bra) {
                if (i.fst == min1) {
                    comp.snd += acc * (ll)i.snd;
                    acc += i.snd;
                }
            }
        }
        if (comp.fst < rta.fst) rta = comp;
        else if (comp.fst == rta.fst) rta.snd += comp.snd;
    }

    /*
    vector<ii> otb;
    int acc = 0;
    forn(i,sz(bra)) {
        if (i && bra[i-1].fst != bra[i].fst) {
            otb.pb({bra[i-1].fst, acc});
            acc = 0;
        }
        acc += bra[i].snd;
    }
    if (acc) otb.pb({bra.back().fst,acc});
    if (sz(otb) >= 2) {
        pll auxi = {otb[0].fst+otb[1].fst, otb[1].fst*(ll)otb[1].snd};
        if (auxi.fst < rta.fst) rta = auxi;
        else if (auxi.fst == rta.fst) rta.snd += auxi.snd;
        cerr << "!!!" << st << ' ' << otb[0].fst << ' ' << otb[0].snd << ' ' << otb[1].fst << ' ' << otb[1].snd << endl;
    }
        */

    return cur;
}

int main() {
    FAST_IO;

    int n; cin >> n;
    forn(i,n) cin >> watch[i];

    forn(i,n-1) {
        int u,v; cin >> u >> v; --u, --v;
        G[u].pb(v), G[v].pb(u);
    }

    dfs(0);

    cout << rta.fst << ' ' << rta.snd << '\n';

    return 0;
}
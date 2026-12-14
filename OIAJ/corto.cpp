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

int const MAXN = 2.5e5+5;

vi G[MAXN];
vector<ii> edges;
bitset<MAXN> done;

int corto(vector<int> &t, vector<int> &e) {
    int n = sz(t);
    edges.pb({0,1});
    int nod = 2;
    for (auto &i : e) --i;
    forn(i,n) {
        if (t[i] == 1) {
            edges.pb({edges[e[i]].fst,nod});
            edges[e[i]].fst = nod++;
        }
        else {
            edges.pb({edges[e[i]].fst,nod});
            edges.pb({nod++,edges[e[i]].snd});
        }
    }
    for (auto &i : edges) G[i.fst].pb(i.snd);
    queue<ii> Q;
    Q.push({0,0}); done[0] = true;
    while (!Q.empty()) {
        auto e = Q.front(); Q.pop();
        if (e.fst == 1) return e.snd;
        for (auto &i : G[e.fst])
            if (!done[i]) {
                done[i] = true;
                Q.push({i,e.snd+1});
            }
    }
    assert(false);
    return -1;
}

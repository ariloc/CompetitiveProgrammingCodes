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

int arr[MAXN];
vi G[MAXN];
bitset<MAXN> done,bod;
int cnt = 0;
int rta[MAXN];

bool dfs(int st, int p = -1) {
    done[st] = true;
    bool ok = true;
    for (auto &i : G[st]) if (!done[i]) ok &= dfs(i,st);
    bool yes = ok && p != -1 && arr[st] < arr[p];
    if (yes) ++cnt; else bod[st] = true;
    return yes;
}

void dfs2(int st, int d = 0) {
    done[st] = true;
    if (bod[st]) d = 0;
    rta[st] = cnt+d;
    for (auto &i : G[st]) if (!done[i]) dfs2(i,d+1);
}

int main() {
    FAST_IO;

    int t; cin >> t;
    forn(_,t) {
        int n; cin >> n;

        cnt = 0;
        forn(i,n) G[i].clear(), done[i] = bod[i] = false;

        forn(i,n) cin >> arr[i];

        forn(i,n-1) {
            int u,v; cin >> u >> v; --u, --v;
            G[u].pb(v), G[v].pb(u);
        }

        ii maxi = {-INF,-1};
        forn(i,n) maxi = max(maxi,{arr[i],i});

        dfs(maxi.snd);

        cnt = n-cnt;
        forn(i,n) done[i] = false;
        dfs2(maxi.snd);

        forn(i,n) cout << rta[i] << ' ';
        cout << '\n';
    }

    return 0;
}
